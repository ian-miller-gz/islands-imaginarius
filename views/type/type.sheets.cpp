// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.hpp"

namespace {
using namespace PHOTO;
using SHEET::Field;

constexpr Float FONT = 132, STYLE = 104;

auto made(Flag standing) -> SHEET::Sheet {
  SHEET::Sheet sheet{
    VIEWS::TYPING::NAME,
    "",
    {{.id = "font", .kind = SHEET::CELL, .most = FONT},
     {.id = "style", .kind = SHEET::CELL, .most = STYLE},
     {"size", SHEET::NUMBER, 1, 1296, 48, 1, 3, {}, false, 0, SHEET::SIZE},
     {.id = "align",
      .kind = SHEET::MARKS,
      .words = {"text.left", "text.centre", "text.right"}},
     {.id = "fill", .kind = SHEET::COLOUR},
     {.id = "leading", .most = 5000, .places = 1, .bend = 3},
     {.id = "tracking", .least = -200, .most = 1000}}};
  if (!standing) return sheet;
  sheet.fields.push_back({.id = "cancel", .kind = SHEET::ACT});
  sheet.fields.push_back({.id = "apply", .kind = SHEET::ACT});
  return sheet;
}

}  // namespace

auto PHOTO::VIEWS::TYPING::sheet(Flag standing) -> const SHEET::Sheet& {
  static const SHEET::Sheet plain = ::made(false), borrowed = ::made(true);
  return standing ? borrowed : plain;
}
