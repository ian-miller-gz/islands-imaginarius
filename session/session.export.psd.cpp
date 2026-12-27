// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../export.hpp"
#include "../psd.hpp"

namespace {
using namespace PHOTO;

constexpr Whole RANK = 30;

auto written(
  const PICTURE::Picture &picture, const EXPORT::Share &share,
  Vector<Byte> &out) -> Flag {
  const auto work = PSD::begin(picture);
  const auto turned = [&work](Whole part) { return PSD::turn(*work, part); };
  if (!share(PSD::parts(*work), turned)) return false;
  out = PSD::done(*work);
  return true;
}

const Flag filed = EXPORT::offer(
  {.name = "psd",
   .title = "PSD",
   .ending = ".psd",
   .rank = ::RANK,
   .widest = PSD::WIDEST,
   .clear = true,
   .layered = ::written,
   .lost = PSD::lost});

}  // namespace
