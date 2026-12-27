// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SAMPLE;

struct Stop {
  Float at = 0;
  Light light;
};
constexpr Stop STOPS[] = {{0.00f, {24, 38, 78}},    {0.22f, {58, 78, 130}},
                          {0.40f, {140, 118, 158}}, {0.52f, {226, 150, 138}},
                          {0.62f, {252, 192, 132}}, {0.74f, {255, 226, 170}}};
constexpr Light LIT = {255, 206, 176}, WARM = {255, 214, 150, 0};
constexpr Light DISC = {255, 246, 220};
constexpr Float WEST = 1.02f, NORTH = 0.49f, ROUND = 0.052f;

auto graded(Float y) -> Light {
  const auto *next = std::ranges::find_if(
    ::STOPS, [y](const Stop &stop) { return y < stop.at; });
  if (next == std::end(::STOPS)) return std::prev(next)->light;
  const Stop &last = *std::prev(next);
  return mixed(last.light, next->light, (y - last.at) / (next->at - last.at));
}

auto clouded(Point at) -> Float {
  const auto [x, y] = at;
  const Float deep = eased(0.04f, 0.36f, y);
  if (deep <= 0.0f) return 0.0f;
  const Float cloud = cloudy(x * 1.7f + 0.8f * y, y * 9.0f + 0.6f * x);
  return eased(0.50f, 0.78f, cloud) * deep;
}

}  // namespace

auto PHOTO::SAMPLE::placed(const Scene &scene, PICTURE::Cell cell) -> Point {
  const Float high = Float(scene.size.h);
  return {(Float(cell.x) + 0.5f) / high, (Float(cell.y) + 0.5f) / high};
}

auto PHOTO::SAMPLE::sky(const Scene &scene, Point at) -> Light {
  const auto [x, y] = at;
  Light light = ::graded(y);
  if (y < SHORE) light = mixed(light, ::LIT, 0.75f * ::clouded(at));
  const Float high = Float(scene.size.h);
  const Float even = chance(Integer(x * high), Integer(y * high)) - 0.5f;
  light.red += even, light.green += even, light.blue += even;
  return light;
}

auto PHOTO::SAMPLE::sun(const Scene &scene, Point at) -> Light {
  const Float away = std::hypot(at.x - ::WEST, at.y - ::NORTH);
  const Float edge = 1.0f / Float(scene.size.h);
  const Float disc = 1.0f - eased(::ROUND - edge, ::ROUND + edge, away);
  const Float glow = std::max(1.0f - away / 0.46f, 0.0f);
  Light light = mixed(::WARM, ::DISC, disc);
  light.alpha = std::max(disc, 0.72f * glow * glow * glow);
  return light;
}

auto PHOTO::SAMPLE::edged(const Scene &scene, Point at) -> Float {
  const Float wide = Float(scene.size.w) / Float(scene.size.h);
  const Float x = at.x / wide * 2.0f - 1.0f, y = at.y * 2.0f - 1.0f;
  return eased(0.55f, 1.35f, std::hypot(x, y));
}
