// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

auto pictured(Pen &pen, const Field &field, const Box &at) -> Float {
  const String own = id(pen, field);
  node(pen, "button " + own + " style=place", {at.x, at.y, MARK, at.h});
  node(
    pen,
    "image " + own + ".mark style=ink frame=mark." + String(field.words.front()) +
      ":0,0",
    {6, 4, 16, 16}, "", true);
  hint(pen, own, hinted(pen, field.id));
  return MARK;
}

}  // namespace

auto PHOTO::SHEET::act(Pen &pen, const Field &field, const Box &at) -> Float {
  if (!field.words.empty()) return ::pictured(pen, field, at);
  const String said = shown(pen, field), own = id(pen, field);
  const Flag calls = std::string_view(field.id) == "apply";
  const Flag leaves = std::string_view(field.id) == "cancel";
  const Float wide =
    calls || leaves ? BUTTON : Float(signs(said)) * SIGN + 20;
  node(
    pen,
    "button " + own + (calls ? " style=call" : " style=place") + " size=14",
    {at.x, at.y, wide, at.h}, said);
  hint(pen, own, hinted(pen, field.id));
  return wide;
}
