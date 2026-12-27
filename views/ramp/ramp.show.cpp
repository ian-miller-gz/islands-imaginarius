// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "ramp.hpp"
#include "ramp.seats.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::RAMP::SEATS;
using RAMP::state;
namespace STOPS = RECIPE::STOPS;

constexpr STRING::Hot ROWS[] = {"ramp.stop", "ramp.veil"};
constexpr STRING::Hot RIM = "ramp.rim", CHOSEN = "accent";
constexpr Float AIR = 1.0f;
constexpr Float DOWNS[] = {NORTH + DEEP + AIR, NORTH - MARK - AIR};

constexpr Float DEEPS[] = {270.0f, 196.0f}, FEET[] = {234.0f, 160.0f};
constexpr STRING::Hot COLOURED[] = {
  "ramp.square", "ramp.hue", "ramp.hex", "ramp.first", "ramp.second"};
constexpr STRING::Hot VEILED[] = {
  "ramp.opacity.name", "ramp.opacity.bar", "ramp.opacity"};

auto inked(STOPS::Kind kind, Whole at) -> GFX::Color {
  const RAMP::Ramp &ramp = state().now.ramp;
  if (kind == STOPS::COLOURS) {
    const auto &[red, green, blue] = ramp.stops[at].colour;
    return {red, green, blue, 1.0f};
  }
  const Float grey = 1.0f - ramp.veils[at].opacity / 100.0f;
  return {grey, grey, grey, 1.0f};
}

void marked(GUI::Handle page, STOPS::Kind kind, Whole at) {
  const String id = std::format("{}.{}", ::ROWS[kind], at);
  const Flag stands = at < STOPS::count(state().now.ramp, kind);
  GUI::set(page, id.c_str(), GUI::Visibility{stands});
  if (!stands) return;
  const Flag chosen = state().kind == kind && state().stop == at;
  const Float x =
    WEST + STOPS::place(state().now.ramp, kind, at) / 100.0f * WIDE;
  GUI::set(
    page, id.c_str(), GUI::Position{x - MARK / 2.0f, ::DOWNS[kind]});
  GUI::set(page, id.c_str(), GUI::Depth{chosen ? 2.0f : 1.0f});
  GUI::set(
    page, (id + ".rim").c_str(), GUI::Style{chosen ? ::CHOSEN : ::RIM});
  GUI::set(page, (id + ".ink").c_str(), ::inked(kind, at));
}

void footed(GUI::Handle page) {
  const Flag coloured = state().kind == STOPS::COLOURS;
  for (const STRING::Hot id : ::COLOURED)
    GUI::set(page, id, GUI::Visibility{coloured});
  for (const STRING::Hot id : ::VEILED)
    GUI::set(page, id, GUI::Visibility{!coloured});
  GUI::set(page, "ramp.window", GUI::Extent{300.0f, ::DEEPS[state().kind]});
  GUI::set(
    page, "ramp.foot", GUI::Position{0.0f, ::FEET[state().kind]});
  const Flag idle =
    STOPS::count(state().now.ramp, state().kind) <= STOPS::LEAST;
  GUI::set(page, "ramp.delete.mark", GUI::Style{idle ? "layer.off" : "ink"});
}

}  // namespace

void PHOTO::VIEWS::RAMP::show(GUI::Handle page) {
  for (const STOPS::Kind kind : {STOPS::COLOURS, STOPS::VEILS})
    for (Whole at = 0; at < STOPS::MOST; ++at) ::marked(page, kind, at);
  ::footed(page);
}
