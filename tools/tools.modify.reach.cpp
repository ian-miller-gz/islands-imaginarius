// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.modify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::MODIFY;

constexpr Channel HALF = 128;

auto far(
  const Cover &cover, const Window &window, Flag selected, const Share &share)
  -> Vector<Float> {
  PICTURE::DISTANCE::Seeds seeds;
  seeds.wide = Whole(window.to.x - window.from.x);
  seeds.high = Whole(window.to.y - window.from.y);
  seeds.set.resize(seeds.wide * seeds.high);
  const auto part = [&](Whole at) {
    Vector<Channel> row(seeds.wide);
    const Whole last = std::min((at + 1) * LANES, seeds.high);
    for (Whole y = at * LANES; y < last; ++y) {
      Byte *set = seeds.set.data() + y * seeds.wide;
      read(
        cover, window.from.y + Integer(y), window.from.x, window.to.x,
        row.data());
      for (Whole x = 0; x < seeds.wide; ++x)
        set[x] = Byte((row[x] >= ::HALF) == selected);
    }
    return true;
  };
  if (!share((seeds.high + LANES - 1) / LANES, part)) return {};
  return PICTURE::DISTANCE::far(seeds, share);
}

auto toned(
  const Cover &cover, const Window &window, const Vector<Float> &far,
  Float rise, Float slope, const Share &share) -> Cover {
  const Whole wide = Whole(window.to.x - window.from.x);
  const auto tone = [&](Integer y, Integer from, Integer to, Channel *row) {
    const Float *line = far.data() + Whole(y - window.from.y) * wide +
                        Whole(from - window.from.x);
    for (Integer x = 0; x < to - from; ++x)
      row[x] =
        Channel(std::clamp(rise + slope * line[x], 0.0f, 1.0f) * 255.0f + 0.5f);
  };
  return laid(cover, window, tone, share);
}

void framed(const Cover &cover, const Window &window, Vector<Float> &far) {
  const Integer east = Integer(cover.size.w), south = Integer(cover.size.h);
  Float *cell = far.data();
  for (Integer y = window.from.y; y < window.to.y; ++y)
    for (Integer x = window.from.x; x < window.to.x; ++x, ++cell)
      *cell =
        std::min(*cell, Float(std::min({x + 1, y + 1, east - x, south - y})));
}

}  // namespace

auto PHOTO::TOOLS::MODIFY::expanded(
  const Cover &cover, Float by, const Share &share) -> Cover {
  const Window window = widened(cover, by + 1.0f);
  const Vector<Float> far = ::far(cover, window, true, share);
  if (far.empty()) return cover;
  return ::toned(cover, window, far, by + 1.0f, -1.0f, share);
}

auto PHOTO::TOOLS::MODIFY::contracted(
  const Cover &cover, Float by, const Share &share) -> Cover {
  const Window window = widened(cover, 1.0f);
  const Vector<Float> far = ::far(cover, window, false, share);
  if (far.empty()) return cover;
  return ::toned(cover, window, far, -by, 1.0f, share);
}

auto PHOTO::TOOLS::MODIFY::bordered(
  const Cover &cover, Float width, const Share &share) -> Cover {
  const Float half = 0.5f * width;
  const Window window = widened(cover, half + 1.0f);
  Vector<Float> far = ::far(cover, window, true, share);
  Vector<Float> other = ::far(cover, window, false, share);
  if (far.empty() || other.empty()) return cover;
  ::framed(cover, window, other);
  for (Whole at = 0; at < far.size(); ++at) far[at] += other[at];
  return ::toned(cover, window, far, half + 1.0f, -1.0f, share);
}
