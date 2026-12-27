// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "ramp.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RAMP::state;
namespace STOPS = RECIPE::STOPS;

const SHEET::Sheet SHEET = {
  .name = RAMP::NAME,
  .fields = {{.id = "place"}, {.id = "opacity", .resting = 100}}};

auto stood() -> SHEET::Values {
  const auto &[kind, stop] = std::pair(state().kind, state().stop);
  const auto &veils = state().now.ramp.veils;
  const Flag veiled = kind == STOPS::VEILS && stop < veils.size();
  return {
    std::round(STOPS::place(state().now.ramp, kind, stop)),
    veiled ? std::round(veils[stop].opacity) : 100.0f};
}

void taken(const SHEET::Values &before, const SHEET::Values &after) {
  if (after[0] != before[0]) {
    const auto [ramp, stop] = STOPS::moved(
      state().now.ramp, state().kind, state().stop, after[0]);
    RAMP::give(ramp);
    state().stop = stop;
  }
  if (after[1] == before[1] || state().kind != STOPS::VEILS) return;
  RAMP::Ramp ramp = state().now.ramp;
  ramp.veils[state().stop].opacity = after[1];
  RAMP::give(std::move(ramp));
}

}  // namespace

void PHOTO::VIEWS::RAMP::numbers(GUI::Handle page) {
  const SHEET::Values before = ::stood();
  VALUES::Standing standing = {.values = before};
  if (VALUES::turn(NAME, ::SHEET, standing) != VALUES::STILL)
    ::taken(before, standing.values);
  VALUES::loosen(NAME, ::SHEET);
  if (GUI::GET::clicked(page, "ramp.delete")) remove();
}

void PHOTO::VIEWS::RAMP::readied(GUI::Handle page) {
  for (const auto &[name, whose, own] : ready()) {
    const Made &now = state().now;
    if (GUI::GET::clicked(page, name)) {
      give(worn(whose, own), whose);
      choose(STOPS::COLOURS, 0);
    }
    const Flag chosen =
      now.whose == whose &&
      (whose != OWN || written(now.ramp) == written(own));
    GUI::set(page, name, GUI::Style{chosen ? "ramp.on" : "ramp"});
  }
}
