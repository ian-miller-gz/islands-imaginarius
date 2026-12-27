// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.own.hpp"
#include "pen.hpp"

namespace {
const Flag filed = PHOTO::VIEWS::OWN::offer(PHOTO::VIEWS::PEN::sheet());
}  // namespace

using namespace PHOTO;

auto PHOTO::VIEWS::PEN::acts() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    DIRECT,
    "",
    {{.id = "selection", .kind = SHEET::ACT},
     {.id = "paint", .kind = SHEET::ACT},
     {.id = "along", .kind = SHEET::ACT}}};
  return sheet;
}

auto PHOTO::VIEWS::PEN::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet = [] {
    SHEET::Sheet made{
      PEN,
      "",
      {{.id = "mode", .kind = SHEET::CHOICE, .words = {"shape", "path"}},
       {.id = "fill", .kind = SHEET::COLOUR},
       {.id = "stroke", .kind = SHEET::COLOUR},
       {.id = "width",
        .most = RECIPE::FIGURE::THICK,
        .bend = 3,
        .role = SHEET::SIZE}}};
    for (const SHEET::Field &one : acts().fields) made.fields.push_back(one);
    return made;
  }();
  return sheet;
}
