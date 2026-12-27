// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.pen.hpp"

using namespace PHOTO;

void PHOTO::SHEET::swatch(Pen &pen, const Field &field, const Box &at) {
  const String own = id(pen, field);
  const Box inside{2, 2, at.w - 4, 20};
  node(pen, "button " + own + " style=paper", {at.x, at.y + 2, at.w, 24});
  node(
    pen, "image " + own + ".clear frame=colour.sample:0,0", inside, "", true);
  node(pen, "panel " + own + ".ink style=dark", inside, "", true);
  if (*field.needs != '\0')
    node(
      pen, "image " + own + ".none visible=false frame=colour.none:0,0", inside,
      "", true);
}

void PHOTO::SHEET::ramp(Pen &pen, const Field &field, const Box &at) {
  const String own = id(pen, field);
  node(pen, "button " + own + " style=paper", {at.x, at.y + 2, at.w, 24});
  node(
    pen, "image " + own + ".strip visible=false", {2, 2, at.w - 4, 20}, "",
    true);
}
