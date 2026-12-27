// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.table.hpp"

namespace PHOTO::RECIPE::CHART {

struct Image {
  PICTURE::Size size;
  Vector<PICTURE::Colour> pixels;
};

auto image(PICTURE::Size size) -> Image;

struct Box {
  Float x = 0, y = 0, w = 0, h = 0;
};

void filled(Image &image, const Box &box, PICTURE::Colour ink);

struct Span {
  Whole from = 0, to = 256;
};

void columns(
  Image &image, const Box &box, const std::array<Float, 256> &heights,
  PICTURE::Colour ink, const Span &span = {});

void line(
  Image &image, const Box &box, const TABLE::Table &table, Float wide,
  PICTURE::Colour ink);

void grid(Image &image, const Box &box, Whole parts, PICTURE::Colour ink);

void handle(
  Image &image, Float x, Float y, Float side, PICTURE::Colour fill,
  PICTURE::Colour rim);

void knot(
  Image &image, Float x, Float y, Float side, Flag chosen, PICTURE::Colour ink);

struct Tones {
  Float black = 0, middle = 1, white = 255;
};

auto places(const Tones &tones) -> std::array<Float, 3>;

auto nearest(const Tones &tones, Float along) -> Whole;

auto pulled(Tones tones, Whole handle, Float along) -> Tones;

}  // namespace PHOTO::RECIPE::CHART
