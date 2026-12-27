// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROSTER::Tool;

constexpr Whole SLOT = 15;

auto tool(STRING::Hot name, STRING::Hot act, Whole rank) -> Tool {
  return {
    .name = name,
    .key =
      {.area = "Tools",
       .act = act,
       .chord = {.code = Whole('U')},
       .shared = true},
    .tip = [] { return ROSTER::Tip{.size = 1}; },
    .slot = ::SLOT,
    .rank = rank,
    .options = &SHAPE::sheet(name),
    .got = SHAPE::got,
    .set = SHAPE::set};
}

const Flag filed = ROSTER::offer(::tool(SHAPE::RECTANGLE, "Rectangle", 0)) &&
                   ROSTER::offer(::tool(SHAPE::ELLIPSE, "Ellipse", 1)) &&
                   ROSTER::offer(::tool(SHAPE::POLYGON, "Polygon", 2)) &&
                   ROSTER::offer(::tool(SHAPE::LINE, "Line", 3));

}  // namespace

auto PHOTO::VIEWS::SHAPE::hand() -> STRING::Hot {
  const std::string_view name = ROSTER::GET::hand().name;
  for (const STRING::Hot one : {RECTANGLE, ELLIPSE, POLYGON, LINE})
    if (name == one) return one;
  return "";
}
