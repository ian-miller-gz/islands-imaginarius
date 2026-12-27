// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::STROKE;

constexpr Float CLOSE = 0.05f;
constexpr Float PIECES = 512.0f;

struct Curve {
  Place from, left, right, to;
};

auto ending(const Place &handle, const Place &ahead) -> Place {
  const Float square = ahead.x * ahead.x + ahead.y * ahead.y;
  const Float part = (handle.x * ahead.x + handle.y * ahead.y) / square;
  const Place aside = sum(handle, ahead, -part);
  const Float turn =
    std::pow(length(aside) / std::max(length(handle), 1e-6f), 2.0f);
  const Float kept = std::max(1.0f - 2.0f * turn, 0.0f);
  return sum(
    {-aside.x * kept, -aside.y * kept}, ahead, std::max(part, 1.0f / 6.0f));
}

auto curved(const Place &before, const Place &from, const Place &to) -> Curve {
  const Place ahead = sum(to, from, -1.0f);
  const Place way = sum(to, before, -1.0f);
  const Float most = 2.0f * length(ahead), past = length(way);
  const Float part = past > most ? most / past : 1.0f;
  const Place handle = {way.x * part / 6.0f, way.y * part / 6.0f};
  return {
    from, sum(from, handle, 1.0f), sum(to, ::ending(handle, ahead), -1.0f), to};
}

auto aside(const Place &way, const Place &other) -> Float {
  const Float whole = length(other);
  if (whole <= 0.0f) return 0.0f;
  return std::fabs(way.x * other.y - way.y * other.x) / whole;
}

auto pieces(const Curve &curve) -> Whole {
  const auto bend = [&](const Place &a, const Place &b, const Place &c) {
    const Place way = sum(sum(a, b, -2.0f), c, 1.0f);
    return std::max(
      ::aside(way, sum(curve.left, curve.from, -1.0f)),
      ::aside(way, sum(curve.to, curve.right, -1.0f)));
  };
  const Float most = std::max(
    bend(curve.from, curve.left, curve.right),
    bend(curve.left, curve.right, curve.to));
  return Whole(
    std::clamp(std::ceil(std::sqrt(0.75f * most / ::CLOSE)), 1.0f, ::PIECES));
}

auto along(const Curve &curve, Float t) -> Place {
  const Float s = 1.0f - t;
  const Place near = sum(
    {curve.from.x * s * s * s, curve.from.y * s * s * s}, curve.left,
    3.0f * s * s * t);
  return sum(sum(near, curve.right, 3.0f * s * t * t), curve.to, t * t * t);
}

}  // namespace

auto PHOTO::TOOLS::STROKE::length(const Place &way) -> Float {
  return std::hypot(way.x, way.y);
}

auto PHOTO::TOOLS::STROKE::sum(
  const Place &one, const Place &other, Float times) -> Place {
  return {one.x + other.x * times, one.y + other.y * times, one.pressure};
}

auto PHOTO::TOOLS::STROKE::bent(
  const Place &before, const Place &from, const Place &to) -> Vector<Place> {
  const Curve curve = ::curved(before, from, to);
  const Whole count = ::pieces(curve);
  Vector<Place> places;
  for (Whole each = 1; each < count; ++each)
    places.push_back(::along(curve, Float(each) / Float(count)));
  places.push_back(to);
  return places;
}
