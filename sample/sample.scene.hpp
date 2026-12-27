// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../picture.hpp"

namespace PHOTO::SAMPLE {

constexpr Integer REACH = 5;
constexpr Float SLIM = 0.165f;
constexpr Whole RIDGES = 3, ROWS = 2;
constexpr Float SHORE = 0.735f;

struct Light {
  Float red = 0, green = 0, blue = 0, alpha = 1;
};

struct Tree {
  Float x = 0, y = 0, tall = 0;
};

struct Wood {
  Float pace = 0;
  Vector<Tree> trees;
  Vector<Float> banks, tops;
};

struct Scene {
  PICTURE::Size size;
  std::array<Vector<Float>, RIDGES> ridges;
  std::array<Wood, ROWS> woods;
};
auto scene(PICTURE::Size size) -> Scene;

auto wooded(Float x, Float wide) -> Float;

auto wood(Whole row, PICTURE::Size size) -> Wood;

struct Point {
  Float x = 0, y = 0;
};
auto placed(const Scene &scene, PICTURE::Cell cell) -> Point;

auto under(const Scene &scene, Float y, Float line) -> Float;

auto branched(const Scene &scene, Whole row, Whole column, Point at) -> Float;

using Paint = Light (*)(const Scene &scene, Point at);

auto sky(const Scene &scene, Point at) -> Light;
auto sun(const Scene &scene, Point at) -> Light;
auto hills(const Scene &scene, Point at) -> Light;
auto lake(const Scene &scene, Point at) -> Light;
auto trees(const Scene &scene, Point at) -> Light;

auto edged(const Scene &scene, Point at) -> Float;

auto chance(Integer x, Integer y) -> Float;

auto cloudy(Float x, Float y) -> Float;

auto eased(Float from, Float to, Float value) -> Float;

auto mixed(const Light &one, const Light &other, Float part) -> Light;

auto laid(const Light &light, const Light &over) -> Light;

auto rounded(const Light &light) -> PICTURE::Colour;

auto painted(const Scene &scene, Paint paint, Whole tile) -> PICTURE::Tile;

auto shaded(const Scene &scene, Whole tile) -> PICTURE::Shade;

}  // namespace PHOTO::SAMPLE
