// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/gui.hpp>

#include "../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot PAGE = "photo";
constexpr Whole AFTER = 1;
constexpr STRING::Hot STYLES[] = {"ink",   "muted",    "sheet", "box",  "place",
                                  "entry", "selected", "paper", "call"};
constexpr GFX::Color QUIET = {0.8f, 0.8f, 0.8f, 0.8f};

Whole worn = NONE;
Flag lone = false;

void dye(GUI::Handle page, GUI::Theme shade) {
  Vector<GUI::Dye> dyes;
  for (const STRING::Hot name : ::STYLES) {
    const GUI::Properties style = GUI::GET::style(page, name);
    dyes.push_back({name, "color", style.color});
    dyes.push_back({name, "edge", style.edge});
    dyes.push_back({name, "hover", style.hover});
    dyes.push_back({name, "press", style.press});
  }
  const GFX::Color ink = GUI::GET::style(page, "ink").color;
  dyes.push_back({"chrome", "edge", ::lone ? ::QUIET : ink});
  GUI::dye(shade, dyes);
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const Whole now = GUI::GET::generation(page);
  const Flag alone = ROOM::GET::kept().mode >= ROOM::ALONE;
  if (now == 0 || (now == ::worn && alone == ::lone)) return;
  ::worn = now;
  ::lone = alone;
  ::dye(page, FACE::GET::dark() ? GUI::DARK : GUI::LIGHT);
}

const Flag filed = VIEWS::offer(
  Turn{.name = "dyed", .stage = HEAD, .rank = ::AFTER, .turn = ::turned});

}  // namespace
