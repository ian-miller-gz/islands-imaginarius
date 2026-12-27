// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sample.scene.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::SAMPLE;

struct Wave {
  Float deep = 0, pace = 0, from = 0;
};
struct Ridge {
  Float at = 0;
  std::array<Wave, 4> waves;
};
constexpr Ridge RIDGED[] = {
  {0.565f,
   {{{0.040f, 3.1f, 0.4f},
     {0.020f, 7.7f, 2.0f},
     {0.008f, 19.0f, 1.0f},
     {0.003f, 53.0f, 0.0f}}}},
  {0.635f,
   {{{0.030f, 2.3f, 3.6f},
     {0.014f, 6.1f, 0.7f},
     {0.006f, 17.0f, 2.2f},
     {0.002f, 47.0f, 1.0f}}}},
  {0.700f,
   {{{0.020f, 2.9f, 5.2f},
     {0.008f, 5.3f, 1.9f},
     {0.004f, 23.0f, 0.3f},
     {0.001f, 61.0f, 2.0f}}}}};

auto high(const Ridge &ridge, Float x) -> Float {
  Float y = ridge.at;
  for (const auto &[deep, pace, from] : ridge.waves)
    y -= deep * std::sin(x * pace + from);
  return y;
}

}  // namespace

auto PHOTO::SAMPLE::scene(PICTURE::Size size) -> Scene {
  Scene scene{.size = size, .ridges = {}, .woods = {}};
  const Float wide = Float(size.w) / Float(size.h);
  const auto lined = [&](Vector<Float> &line, const auto &height) {
    line.resize(size.w);
    for (Whole x = 0; x < size.w; ++x)
      line[x] = height((Float(x) + 0.5f) / Float(size.h));
  };
  for (Whole one = 0; one < RIDGES; ++one)
    lined(scene.ridges[one], [&](Float x) {
      const Flag last = one + 1 == RIDGES;
      return ::high(::RIDGED[one], x) - (last ? wooded(x, wide) : 0.0f);
    });
  for (Whole one = 0; one < ROWS; ++one) scene.woods[one] = wood(one, size);
  return scene;
}
