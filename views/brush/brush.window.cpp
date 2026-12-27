// SPDX-License-Identifier: AGPL-3.0-or-later
#include "brush.window.hpp"

#include <algorithm>
#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TOOLS::STROKE::Tip;

struct Now {
  STRING::Hot tool = "";
  Flag hard = false;
  VALUES::Standing standing;
};
Now now;

void shown(const Tip &tip) {
  SHEET::Values &values = ::now.standing.values;
  values = {tip.size};
  if (!::now.hard) values.push_back(tip.hardness);
  values.insert(values.end(), {tip.spacing, tip.angle, tip.roundness});
}

void kept(const Tip &tip) {
  OWN::set(::now.tool, "size", tip.size);
  if (!::now.hard) OWN::set(::now.tool, "hardness", tip.hardness);
  OWN::shape(::now.tool, {tip.spacing, tip.angle, tip.roundness});
}

auto told() -> Tip {
  const auto number = [](STRING::Hot id) {
    return SHEET::told(BRUSH::sheet(::now.hard), ::now.standing.values, id);
  };
  return {
    .size = number("size"),
    .hardness = number("hardness"),
    .spacing = number("spacing"),
    .angle = number("angle"),
    .roundness = number("roundness")};
}

auto alike(const Tip &one, const Tip &other) -> Flag {
  return one.size == other.size && one.spacing == other.spacing &&
         one.angle == other.angle && one.roundness == other.roundness &&
         (::now.hard || one.hardness == other.hardness);
}

void ready(GUI::Handle page) {
  const Tip tip = STROKE::GET::tip();
  Flag found = false;
  for (Whole each = 0; each < BRUSH::ready().size(); ++each) {
    const STRING::Hot id = BRUSH::button(each);
    const Flag worn = !found && ::alike(BRUSH::ready()[each].tip, tip);
    found = found || worn;
    GUI::set(page, id, GUI::Style{worn ? "outline" : "row"});
    if (GUI::GET::clicked(page, id)) ::kept(BRUSH::ready()[each].tip);
  }
}

void turned() {
  const Tip tip = STROKE::GET::tip();
  const Flag same = std::string_view(::now.tool) == ROSTER::GET::hand().name;
  if (!same || tip.size == 0 || tip.hard != ::now.hard)
    return RAISED::lower();
  ::shown(tip);
  const VALUES::Told told =
    VALUES::turn(BRUSH::WINDOW, BRUSH::sheet(::now.hard), ::now.standing);
  if (told != VALUES::STILL) ::kept(::told());
  ::ready(RAISED::GET::page());
}

void under(GFX::Pass &pass, const GFX::Viewport &) {
  VALUES::lay(pass, BRUSH::WINDOW, BRUSH::sheet(::now.hard), ::now.standing);
}

const Flag filed = RAISED::offer(
  {.name = BRUSH::WINDOW,
   .panel = BRUSH::PANEL,
   .title = "nib.title",
   .first = "nib.size",
   .lets = true,
   .opened = ::turned,
   .turn = ::turned,
   .under = ::under});

}  // namespace

void PHOTO::VIEWS::BRUSH::raise(const RAISED::Control &at) {
  const Tip tip = STROKE::GET::tip();
  if (tip.size == 0) return;
  ::now = {.tool = ROSTER::GET::hand().name, .hard = tip.hard};
  const String text = page(tip.hard);
  FACE::give(WINDOW, Vector<Byte>(text.begin(), text.end()));
  RAISED::raise(WINDOW, at);
}
