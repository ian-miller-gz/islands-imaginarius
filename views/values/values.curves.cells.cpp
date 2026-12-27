// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "values.curves.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;

const SHEET::Sheet CELLS = {
  .name = "curves",
  .fields = {
    {.id = "graph.input", .most = 255}, {.id = "graph.output", .most = 255}}};

void looked(GUI::Handle page, const String &id, Flag idle) {
  const String bar = id + ".bar", name = id + ".name";
  GUI::set(page, id.c_str(), GUI::Style{idle ? "paper.idle" : "paper"});
  GUI::set(page, bar.c_str(), GUI::Style{idle ? "slider.idle" : "slider"});
  GUI::set(page, name.c_str(), GUI::Style{idle ? "muted" : "ink"});
  if (!idle) return;
  GUI::set(page, id.c_str(), GUI::Text{""});
  GUI::set(page, bar.c_str(), GUI::Value{0.0f});
}

}  // namespace

auto PHOTO::VIEWS::VALUES::CURVES::typed(
  STRING::Hot page, Shown &shown, Knots &now) -> Told {
  const GUI::Handle document = FACE::GET::page(page);
  const Whole knot = shown.hold.knot;
  const Flag idle = knot >= now.size();
  Standing ends;
  ends.values =
    idle ? SHEET::Values{0, 0} : SHEET::Values{now[knot].in, now[knot].out};
  Told told = STILL;
  for (Whole one = 0; one < ::CELLS.fields.size(); ++one) {
    const STRING::Hot id =
      kept(String(::CELLS.name) + "." + ::CELLS.fields[one].id);
    told = std::max(told, numbered({page, document, ::CELLS, one, id, ends}));
    ::looked(document, id, idle);
  }
  if (idle || told == STILL) return STILL;
  now = RECIPE::CURVE::moved(now, knot, {ends.values[0], ends.values[1]});
  return told;
}
