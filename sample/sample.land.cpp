// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SAMPLE;

constexpr Light MIST = {244, 184, 156};
constexpr Light SLOPES[] = {{150, 122, 162}, {92, 88, 136}, {44, 56, 92}};
constexpr Float CRESTS[] = {0.0f, 0.0f, 0.70f};
constexpr Light WOODS[] = {{48, 66, 90}, {20, 30, 44}};
constexpr Light EARTH = {28, 42, 48};
constexpr Float DEEP = 0.13f, THICK = 0.60f, HEAD = 0.55f;

auto column(const Scene &scene, Float x) -> Whole {
  const Integer at = Integer(x * Float(scene.size.h));
  return Whole(std::clamp<Integer>(at, 0, Integer(scene.size.w) - 1));
}

auto over(const Light &light, Light upper, Float part) -> Light {
  upper.alpha = part + light.alpha * (1.0f - part);
  if (upper.alpha <= 0.0f) return light;
  Light sum = mixed(light, upper, part / upper.alpha);
  sum.alpha = upper.alpha;
  return sum;
}

}  // namespace

auto PHOTO::SAMPLE::under(const Scene &scene, Float y, Float line) -> Float {
  return std::clamp((y - line) * Float(scene.size.h) + 0.5f, 0.0f, 1.0f);
}

auto PHOTO::SAMPLE::hills(const Scene &scene, Point at) -> Light {
  Light light{0, 0, 0, 0};
  const Whole column = ::column(scene, at.x);
  for (Whole ridge = 0; ridge < RIDGES; ++ridge) {
    const Float line = scene.ridges[ridge][column];
    const Float part = under(scene, at.y, line);
    if (part <= 0.0f) continue;
    const Float crest = std::max(line, ::CRESTS[ridge]);
    const Float mist = ::THICK * eased(0.0f, ::DEEP, at.y - crest);
    light = ::over(light, mixed(::SLOPES[ridge], ::MIST, mist), part);
  }
  return light;
}

auto PHOTO::SAMPLE::trees(const Scene &scene, Point at) -> Light {
  Light light{0, 0, 0, 0};
  const Whole column = ::column(scene, at.x);
  for (Whole row = 0; row < ROWS; ++row) {
    const Float part = branched(scene, row, column, at);
    if (part <= 0.0f) continue;
    const Float deep = eased(::HEAD, 1.0f, at.y);
    light = ::over(light, mixed(::WOODS[row], ::EARTH, deep), part);
  }
  return light;
}
