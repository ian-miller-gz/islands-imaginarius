// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Colour;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HANDS = SESSION::COLOURS::GET;

constexpr STRING::Hot APPLY = "fill.apply", CANCEL = "fill.cancel";
constexpr PHOTO::PALETTE::Channel FULL = PHOTO::PALETTE::WHOLE, HALF = 128;

enum Place { WITH, MODE, OPACITY, KEEP };

const SHEET::Sheet SHEET = {
  .name = FILL::WINDOW,
  .title = "edit.fill",
  .fields = {
    {.id = "with",
     .kind = SHEET::CHOICE,
     .words = {"foreground", "background", "black", "white", "grey"}},
    {.id = "mode", .kind = SHEET::CHOICE, .words = ROWS::modes()},
    {.id = "opacity", .least = 1, .resting = 100},
    {.id = "keep", .kind = SHEET::TICK}}};

VALUES::Standing standing;

auto coloured(Whole with) -> Colour {
  const Colour fixed[] = {
    HANDS::first(),
    HANDS::second(),
    {0, 0, 0, ::FULL},
    {::FULL, ::FULL, ::FULL, ::FULL},
    {::HALF, ::HALF, ::HALF, ::FULL}};
  return fixed[with];
}

void applied() {
  const SHEET::Values &values = ::standing.values;
  FILL::lay(
    DOCUMENTS::GET::front(),
    {.colour = ::coloured(Whole(values[::WITH])),
     .way =
       {.blend = PICTURE::Blend(values[::MODE]),
        .opacity = Whole(values[::OPACITY])},
     .keep = values[::KEEP] > 0.0f});
  RAISED::lower();
}

void turned() {
  if (DOCUMENTS::GET::front() == 0) return RAISED::lower();
  VALUES::turn(FILL::WINDOW, ::SHEET, ::standing);
  const GUI::Handle page = RAISED::GET::page();
  if (GUI::GET::clicked(page, ::APPLY)) return ::applied();
  if (GUI::GET::clicked(page, ::CANCEL)) RAISED::lower();
}

const Flag filed = RAISED::offer(
  {.name = FILL::WINDOW,
   .panel = "fill.window",
   .title = "edit.fill",
   .first = "fill.opacity",
   .call = ::APPLY,
   .seat = RAISED::CANVAS,
   .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::FILL::raise() {
  RAISED::raise(WINDOW, BAR::at("edit"));
}
