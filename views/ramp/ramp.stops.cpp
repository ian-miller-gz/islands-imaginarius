// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/gui/nga.hpp>

#include "ramp.hpp"
#include "ramp.seats.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::RAMP::SEATS;
using RAMP::Pull;
using RAMP::Spot;
using RAMP::state;
namespace STOPS = RECIPE::STOPS;

constexpr Float FAR = 24.0f;

auto placed(Float x) -> Float { return (x - WEST) / WIDE * 100.0f; }

void begun(const Spot &at) {
  const Float middle = NORTH + DEEP / 2.0f;
  const STOPS::Kind kind = at.y < middle ? STOPS::VEILS : STOPS::COLOURS;
  const Float place = ::placed(at.x), within = REACH / WIDE * 100.0f;
  const RAMP::Ramp &ramp = state().now.ramp;
  const Whole near = STOPS::near(ramp, kind, place, within);
  if (near != NONE) {
    state().pull = {true, ramp, near};
    return RAMP::choose(kind, near);
  }
  const auto &[made, stop] = STOPS::added(ramp, kind, std::round(place));
  if (stop == NONE) return;
  state().pull = {true, made, stop};
  RAMP::give(made);
  RAMP::choose(kind, stop);
}

auto away(const Spot &at) -> Flag {
  const Pull &pull = state().pull;
  if (STOPS::count(pull.before, state().kind) <= STOPS::LEAST) return false;
  return state().kind == STOPS::VEILS ? at.y < -::FAR
                                      : at.y > HIGH + ::FAR;
}

void followed(const Spot &at) {
  const Pull &pull = state().pull;
  const auto &[ramp, stop] =
    ::away(at)
      ? STOPS::removed(pull.before, state().kind, pull.stop)
      : STOPS::moved(
          pull.before, state().kind, pull.stop, std::round(::placed(at.x)));
  if (RAMP::written(ramp) == RAMP::written(state().now.ramp)) return;
  RAMP::give(ramp);
  RAMP::choose(state().kind, stop);
}

}  // namespace

auto PHOTO::VIEWS::RAMP::spot(GUI::Handle page, STRING::Hot board) -> Spot {
  const GUI::NGA::Ask press = GUI::NGA::GET::pressed(page, board);
  const GUI::NGA::Ask stroke = GUI::NGA::GET::stroked(page, board);
  const GUI::NGA::Ask lift = GUI::NGA::GET::lifted(page, board);
  const GUI::NGA::Ask &last = lift.asked ? lift : stroke.asked ? stroke : press;
  const auto [w, h] = GUI::GET::extent(page, board);
  GUI::NGA::set(page, board, GUI::NGA::Bounds{0.0f, w, 0.0f, h});
  return {last.x, last.y, press.asked, last.asked};
}

void PHOTO::VIEWS::RAMP::stops(GUI::Handle page) {
  const Spot at = spot(page, BOARD);
  static Float from = 0.0f;
  static Flag pulled = false;
  if (at.opened) {
    ::begun(at);
    from = at.x;
    pulled = false;
  }
  if (!state().pull.stands) return;
  pulled = pulled || std::fabs(at.x - from) >= 2.0f;
  if (at.stands && (pulled || ::away(at))) ::followed(at);
  if (!at.stands) state().pull.stands = false;
}
