// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include <algorithm>
#include <cstring>

#include "convert.jpeg.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;
using Line = Vector<Float>;

constexpr Whole STRIP = 16;
constexpr Float NEAR = 0.75f, FAR = 0.25f, MIDDLE = 128.0f;

void across(const Frame &frame, const Plane &plane, Whole y, Line &to) {
  const Whole by = frame.down / plane.down, wide = plane.columns * SIDE;
  const Whole near = std::min(y / by, plane.high - 1);
  const Whole next = y % 2 == 0 ? std::max<Whole>(near, 1) - 1
                                : std::min(near + 1, plane.high - 1);
  const std::uint8_t *one = &plane.pixels[near * wide];
  const std::uint8_t *other = &plane.pixels[(by == 2 ? next : near) * wide];
  Float *made = to.data();
  for (Whole from = 0; from < wide; from += SIDE)
#pragma GCC ivdep
    for (Whole x = from; x < from + SIDE; ++x)
      made[x] = Float(int(one[x])) * ::NEAR + Float(int(other[x])) * ::FAR;
}

void along(const Line &from, Whole wide, Whole by, Whole most, Line &to) {
  if (by == 1) return void(std::copy_n(from.data(), most, to.data()));
  if (by != 2) {
    for (Whole x = 0; x < most; ++x) to[x] = from[std::min(x / by, wide - 1)];
    return;
  }
  const Float *row = from.data();
  Float *made = to.data();
  for (Whole x = 1; x + 1 < wide; ++x) {
    made[2 * x] = row[x] * ::NEAR + row[x - 1] * ::FAR;
    made[2 * x + 1] = row[x] * ::NEAR + row[x + 1] * ::FAR;
  }
  const Whole last = wide - 1;
  made[0] = row[0];
  made[1] = row[0] * ::NEAR + row[std::min<Whole>(1, last)] * ::FAR;
  made[2 * last] =
    row[last] * ::NEAR + row[std::max<Whole>(last, 1) - 1] * ::FAR;
  if (last > 0) made[2 * last + 1] = row[last];
}

[[gnu::always_inline]] inline auto byte(Float value) -> std::uint32_t {
  const Float held = value > 0.0f ? (value < 255.0f ? value : 255.0f) : 0.0f;
  return std::uint32_t(std::int32_t(held + 0.5f));
}

void mixed(
  const Float *light, const Float *blue, const Float *red, std::uint32_t *to) {
#pragma GCC ivdep
  for (Whole x = 0; x < STRIP; ++x) {
    const Float b = blue[x] - ::MIDDLE, r = red[x] - ::MIDDLE;
    to[x] = ::byte(light[x] + 1.402f * r) |
            ::byte(light[x] - 0.344136f * b - 0.714136f * r) << 8 |
            ::byte(light[x] + 1.772f * b) << 16 | 0xFF000000u;
  }
}

}  // namespace

void PHOTO::CONVERT::JPEG::coloured(
  const Frame &frame, Whole from, Whole to, Byte *rgba) {
  const Whole wide = frame.size.w;
  std::array<Line, 3> lines;
  for (Line &line : lines) line.assign(wide + ::STRIP, ::MIDDLE);
  Line row(frame.columns * frame.across * SIDE);
  Vector<std::uint32_t> made(wide + ::STRIP);
  for (Whole y = from; y < to; ++y) {
    for (Whole each = 0; each < frame.planes.size(); ++each) {
      const Plane &plane = frame.planes[each];
      ::across(frame, plane, y, row);
      ::along(row, plane.wide, frame.across / plane.across, wide, lines[each]);
    }
    for (Whole x = 0; x < wide; x += ::STRIP)
      ::mixed(&lines[0][x], &lines[1][x], &lines[2][x], &made[x]);
    std::memcpy(rgba + y * wide * 4, made.data(), wide * 4);
  }
}
