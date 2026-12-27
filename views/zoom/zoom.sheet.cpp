// SPDX-License-Identifier: AGPL-3.0-or-later
#include "zoom.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHEET::Field;

const Field WAY = {.id = "way", .kind = SHEET::CHOICE, .words = {"in", "out"}};

constexpr auto (*ACTS[])() -> Flag = {
  ZOOM::fit, [] { return ZOOM::to(1.0f); }, ZOOM::fill};

Flag out = false;

auto act(STRING::Hot id) -> Field { return {.id = id, .kind = SHEET::ACT}; }

}  // namespace

auto PHOTO::VIEWS::ZOOM::hand() -> const SHEET::Sheet & {
  static const SHEET::Sheet own = {
    "hand", "", {::act("fit"), ::act("actual"), ::act("cover")}};
  return own;
}

auto PHOTO::VIEWS::ZOOM::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet own = {
    "zoom", "", {::WAY, ::act("fit"), ::act("actual"), ::act("cover")}};
  return own;
}

auto PHOTO::VIEWS::ZOOM::got() -> SHEET::Values {
  SHEET::Values values = SHEET::rest(sheet());
  values.front() = ::out ? 1.0f : 0.0f;
  return values;
}

void PHOTO::VIEWS::ZOOM::set(const SHEET::Values &values) {
  ::out = values.front() > 0.0f;
}

void PHOTO::VIEWS::ZOOM::press(Whole place) {
  static_cast<void>(::ACTS[place]());
}
