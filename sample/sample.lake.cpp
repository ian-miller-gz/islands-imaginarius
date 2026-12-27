// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SAMPLE;

constexpr Light WATER = {28, 44, 82}, GOLD = {255, 224, 172};
constexpr Float FAR = 0.03f;
constexpr Float SUNWARD = 1.02f;
constexpr Float AXIS = 0.75f;

struct Wave {
  Float down = 0, high = 0, fine = 0;
};

auto wave(Point at) -> Wave {
  const Float down = at.y - SHORE;
  const Float far = 1.0f / (down + ::FAR);
  const Float x = (at.x - ::AXIS) * far, y = far * 7.0f;
  return {
    down, cloudy(x * 1.3f + 40.0f, y) - 0.5f,
    cloudy(x * 4.0f + 90.0f, y * 2.6f)};
}

auto glitter(const Wave &wave, Float x) -> Float {
  const Float wide = 0.035f + 0.30f * wave.down;
  const Float away = (x - ::SUNWARD) / wide;
  return std::exp(-away * away) * eased(0.46f, 0.60f, wave.fine);
}

}  // namespace

auto PHOTO::SAMPLE::lake(const Scene &scene, Point at) -> Light {
  const Float part = under(scene, at.y, SHORE);
  if (part <= 0.0f) return {0, 0, 0, 0};
  const Wave wave = ::wave(at);
  const Point back = {
    at.x + 0.10f * wave.high * wave.down,
    SHORE - wave.down * (1.0f + 1.1f * wave.high)};
  Light light = hills(scene, back);
  if (light.alpha < 1.0f)
    light = laid(laid(sky(scene, back), sun(scene, back)), light);
  light = mixed(light, ::WATER, 0.22f + 1.1f * wave.down);
  light = mixed(light, ::GOLD, 0.85f * ::glitter(wave, at.x));
  light.alpha = part;
  return light;
}
