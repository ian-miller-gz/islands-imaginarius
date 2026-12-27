// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <atomic>
#include <utility>

#include "../composite.hpp"
#include "../resample.hpp"
#include "session.export.coding.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::EXPORT;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr Whole SLICE = 256;
constexpr Float LAID = 0.3f;
constexpr Float SIZED = 0.6f;

auto plate(PICTURE::Picture picture) -> Plated {
  return std::make_shared<Plate>(Plate{.picture = std::move(picture)});
}

void laid(
  Coding &coding, const WORK::Share &share, THREADS::Shared<Float> &done) {
  const PICTURE::Size size = coding.picture.size;
  const Whole all = PICTURE::tiles(size), from = coding.patches.size();
  const Whole count = std::min(::SLICE, all - from);
  coding.patches.resize(from + count);
  const Flag made = share(count, [&](Whole part) {
    coding.patches[from + part] = {
      from + part, COMPOSITE::tile(coding.picture, from + part)};
    return true;
  });
  if (!made) return coding.patches.resize(from);
  done = ::LAID * Float(from + count) / Float(all);
  if (from + count < all) return;
  PICTURE::Picture picture = PICTURE::create(size);
  picture.dots = coding.picture.dots;
  picture.layers.front().tiles =
    PICTURE::with({size, nullptr}, std::exchange(coding.patches, {}));
  coding.whole = ::plate(std::move(picture));
}

void sized(
  Coding &coding, const WORK::Share &share, THREADS::Shared<Float> &done) {
  const PICTURE::Picture &picture = coding.whole->picture;
  const PICTURE::Size to = sides(picture.size, coding.choice);
  if (to == picture.size) return void(coding.sized = coding.whole);
  const FRAMES::Want want{
    .size = to, .lie = FRAMES::scaled(picture.size, to)};
  const Whole all = FRAMES::parts(picture, want) + 1;
  std::atomic<Whole> count{0};
  Flag whole = true;
  const auto counted = [&](Whole parts, const WORK::Part &part) {
    const Flag made = share(parts, [&](Whole one) {
      if (!part(one)) return false;
      const Float way = std::min(Float(++count) / Float(all), 1.0f);
      done = ::LAID + (::SIZED - ::LAID) * way;
      return true;
    });
    whole = whole && made;
    return made;
  };
  PICTURE::Edit edit = FRAMES::framed(picture, {}, want, "act.size", counted);
  if (whole) coding.sized = ::plate(std::move(edit.after));
}

}  // namespace

auto PHOTO::SESSION::EXPORT::plated(
  Coding &coding, const WORK::Share &share, THREADS::Shared<Float> &done)
  -> Flag {
  if (!coding.whole)
    ::laid(coding, share, done);
  else if (!coding.sized)
    ::sized(coding, share, done);
  else
    return true;
  return false;
}
