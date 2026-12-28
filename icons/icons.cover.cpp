// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <limits>

#include "icons.internal.hpp"

namespace {
using namespace PHOTO::ICONS;

constexpr Float HALF = 0.5f, WHOLE = 255, GAP = 1;

auto apart(Spot spot, Spot from, Spot to) -> Float {
  const Float x = to.x - from.x, y = to.y - from.y, long2 = x * x + y * y;
  const Float along =
    long2 == 0
      ? 0
      : std::clamp(
          ((spot.x - from.x) * x + (spot.y - from.y) * y) / long2, 0.f, 1.f);
  return std::hypot(spot.x - from.x - along * x, spot.y - from.y - along * y);
}

auto deep(const Path &path, Spot spot) -> Float {
  const Float far = away(path, spot);
  if (path.kind == STROKE) return WIDTH / 2 - far;
  const Float inside = within(path, spot) ? far : -far;
  return path.kind == FILL ? inside : inside + GAP;
}

auto covered(const Vector<Path> &paths, Spot spot, Float scale) -> Float {
  Float ink = 0;
  for (const Path &path : paths) {
    const Float share =
      std::clamp(::deep(path, spot) * scale + ::HALF, 0.f, 1.f);
    ink = path.kind == CUT ? std::min(ink, 1 - share)
                           : std::max(ink, share * path.tone);
  }
  return ink;
}

}  // namespace

auto PHOTO::ICONS::away(const Path &path, Spot spot) -> Float {
  Float least = std::numeric_limits<Float>::max();
  for (const Line &line : path.lines) {
    if (line.size() == 1)
      least = std::min(least, ::apart(spot, line.front(), line.front()));
    for (Whole at = 1; at < line.size(); ++at)
      least = std::min(least, ::apart(spot, line[at - 1], line[at]));
  }
  return least;
}

auto PHOTO::ICONS::within(const Path &path, Spot spot) -> Flag {
  Flag inside = false;
  for (const Line &line : path.lines)
    for (Whole at = 0; at < line.size(); ++at) {
      const Spot from = line[at], to = line[(at + 1) % line.size()];
      if ((from.y > spot.y) == (to.y > spot.y)) continue;
      const Float along = (spot.y - from.y) / (to.y - from.y);
      if (spot.x < std::lerp(from.x, to.x, along)) inside = !inside;
    }
  return inside;
}

auto PHOTO::ICONS::drawn(const String &paths, Whole side) -> Vector<Byte> {
  const Vector<Path> read = ICONS::read(paths);
  if (read.empty()) return {};
  const Float scale = Float(side) / SIDE;
  Vector<Byte> bytes;
  for (Whole at = 0; at < side * side; ++at) {
    const Spot spot{
      (Float(at % side) + ::HALF) / scale, (Float(at / side) + ::HALF) / scale};
    bytes.push_back(Byte(std::llround(::covered(read, spot, scale) * ::WHOLE)));
  }
  return bytes;
}
