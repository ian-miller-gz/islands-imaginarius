// SPDX-License-Identifier: AGPL-3.0-or-later
#include "crop.sheet.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace CROPS = TOOLS::CROP;

auto side(STRING::Hot id) -> SHEET::Field {
  return {
    .id = id,
    .least = 1,
    .most = Float(PICTURE::MOST),
    .resting = 1,
    .bend = 3};
}

auto button(STRING::Hot id) -> SHEET::Field {
  return {.id = id, .kind = SHEET::ACT};
}

const Flag filed = ROSTER::offer(
  ROSTER::Tool{
    .name = VIEWS::CROP::NAME,
    .key = {.area = "Tools", .act = "Crop", .chord = {.code = Whole('C')}},
    .slot = 4,
    .options = &VIEWS::CROP::sheet(),
    .got = VIEWS::CROP::got,
    .set = VIEWS::CROP::set,
    .act = VIEWS::CROP::press});

}  // namespace

auto PHOTO::VIEWS::CROP::sheet() -> SHEET::Sheet& {
  static SHEET::Sheet own{
    NAME,
    "",
    {{.id = "ratio", .kind = SHEET::CHOICE, .words = ratios()},
     ::button("swap"),
     ::side("width"),
     ::side("height"),
     {.id = "angle",
      .least = -Float(CROPS::STEEP),
      .most = Float(CROPS::STEEP),
      .places = 1},
     {.id = "lines",
      .kind = SHEET::CHOICE,
      .words = {"thirds", "grid", "none"}},
     ::button("cancel"),
     ::button("apply")}};
  return own;
}

void PHOTO::VIEWS::CROP::press(Whole field) {
  if (field == SWAP) swap();
  if (field == CANCEL) static_cast<void>(cancel());
  if (field == APPLY) static_cast<void>(apply());
}

void PHOTO::VIEWS::CROP::dress() {
  sheet().fields[WIDTH].resting = Float(act().size.w);
  sheet().fields[HEIGHT].resting = Float(act().size.h);
  const GUI::Handle page = FACE::GET::page(OPTIONS::NAME);
  if (!GUI::GET::held(page)) act().numbered = false;
  const Flag idle = !GET::cuts() || FRAMING::GET::working();
  GUI::set(page, "crop.cancel", GUI::Style{idle ? "place.idle" : "place"});
  GUI::set(page, "crop.apply", GUI::Style{idle ? "place.idle" : "call"});
}
