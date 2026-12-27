// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.pipettes.hpp"

#include "../views.picked.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;

constexpr STRING::Hot LINES[] = {
  "", "levels.pick.black", "levels.pick.grey", "levels.pick.white"};
constexpr Float SIDE = 20.0f, PITCH = 26.0f;

struct Hold {
  SAMPLE::Pipette pipette = SAMPLE::NOTHING;
  SHEET::Values before;
  Whole frame = 0;
};
Map<String, Hold> holds;

auto lowered() -> Flag {
  Flag held = false;
  for (auto &[page, hold] : ::holds) {
    held = held || PIPETTES::held(page.c_str()) != SAMPLE::NOTHING;
    hold.pipette = SAMPLE::NOTHING;
  }
  return held;
}

void struck(Hold &hold, const CHART::Hand &hand) {
  if (!hand.pressed || hand.y < hand.deep - ::SIDE || hand.x < 0) return;
  const Whole one = Whole(hand.x / ::PITCH);
  if (one > 2 || hand.x - Float(one) * ::PITCH >= ::SIDE) return;
  const auto pipette = SAMPLE::Pipette(one + 1);
  hold.pipette = hold.pipette == pipette ? SAMPLE::NOTHING : pipette;
}

const Flag filed = STEPS::offer(
  {.name = "levels.pick", .rank = STEPS::WINDOW - 1, .escape = ::lowered});

}  // namespace

auto PHOTO::VIEWS::VALUES::PIPETTES::held(STRING::Hot page) -> SAMPLE::Pipette {
  const auto at = ::holds.find(page);
  const Flag stands =
    at != ::holds.end() && at->second.frame + 2 >= TEXTURE::GET::frame();
  return stands ? at->second.pipette : SAMPLE::NOTHING;
}

auto PHOTO::VIEWS::VALUES::PIPETTES::turn(
  STRING::Hot page, CHART::Hand hand, Standing &standing) -> Told {
  const SAMPLE::Pipette stood = held(page);
  Hold &hold = ::holds[page];
  hold.pipette = stood;
  hold.frame = TEXTURE::GET::frame();
  ::struck(hold, hand);
  if (hold.pipette == SAMPLE::NOTHING) return STILL;
  PICKED::ask(page, ::LINES[hold.pipette]);
  const auto pick = PICKED::take(page);
  if (!pick) return STILL;
  if (pick->began) hold.before = standing.values;
  standing.values = pick->dropped
                      ? hold.before
                      : SAMPLE::levels(hold.before, hold.pipette, pick->colour);
  return pick->ended ? SET : PULLED;
}
