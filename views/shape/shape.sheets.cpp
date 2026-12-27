// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHEET::Field;

struct Fields {
  Field mode = {
    .id = "mode", .kind = SHEET::CHOICE, .words = {"shape", "pixels"}};
  Field fill = {.id = "fill", .kind = SHEET::COLOUR};
  Field stroke = {.id = "stroke", .kind = SHEET::COLOUR, .needs = "width"};
  Field width = {
    .id = "width",
    .most = RECIPE::FIGURE::THICK,
    .bend = 3,
    .role = SHEET::SIZE,
    .reach = 200};
  Field radius = {
    .id = "radius", .most = RECIPE::FIGURE::ROUND, .bend = 3, .reach = 500};
  Field sides = {
    .id = "sides", .least = 3, .most = 100, .resting = 5, .bend = 3};
  Field depth = {.id = "depth", .least = 5, .most = 100, .resting = 100};
  Field thickness = {
    .id = "thickness",
    .least = 1,
    .most = RECIPE::FIGURE::THICK,
    .resting = 4,
    .bend = 3,
    .role = SHEET::SIZE,
    .reach = 200};
  Field centred = {.id = "centred", .kind = SHEET::TICK};
};

}  // namespace

auto PHOTO::VIEWS::SHAPE::sheet(std::string_view tool) -> const SHEET::Sheet& {
  static const ::Fields own;
  static const SHEET::Sheet rectangle{
    RECTANGLE,
    "",
    {own.mode, own.fill, own.stroke, own.width, own.radius, own.centred}},
    ellipse{
      ELLIPSE, "", {own.mode, own.fill, own.stroke, own.width, own.centred}},
    polygon{
      POLYGON,
      "",
      {own.mode, own.fill, own.stroke, own.width, own.sides, own.depth,
       own.centred}},
    line{LINE, "", {own.mode, own.fill, own.thickness, own.centred}};
  if (tool == LINE) return line;
  if (tool == POLYGON) return polygon;
  return tool == ELLIPSE ? ellipse : rectangle;
}
