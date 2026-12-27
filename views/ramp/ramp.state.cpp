// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "ramp.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RAMP::state;
using PHOTO::PALETTE::Channel;
namespace STOPS = RECIPE::STOPS;
namespace HSV = PHOTO::PALETTE::HSV;

constexpr Float FULL = 255.0f;
constexpr Whole KEPT = 100;

auto byte(Float part) -> Channel {
  return Channel(std::lround(part * ::FULL));
}

}  // namespace

void PHOTO::VIEWS::RAMP::give(Ramp ramp, Whose whose) {
  state().now = {std::move(ramp), whose};
  state().changed = true;
}

void PHOTO::VIEWS::RAMP::tell() {
  Standing &now = state();
  const Flag held = GUI::GET::held(FACE::GET::page(RAMP::NAME));
  if (!std::exchange(now.changed, false) && (!now.owed || held)) return;
  now.owed = held;
  if (!held) {
    if (now.past.size() == ::KEPT) now.past.erase(now.past.begin());
    now.past.push_back(std::exchange(now.settled, now.now));
  }
  now.subject.take(now.now.ramp, !held);
}

auto PHOTO::VIEWS::RAMP::undo() -> Flag {
  Standing &now = state();
  if (now.owed || now.past.empty()) return false;
  now.now = now.settled = now.past.back();
  now.past.pop_back();
  choose(
    now.kind,
    std::min(now.stop, STOPS::count(now.now.ramp, now.kind) - 1));
  now.subject.take(now.now.ramp, true);
  return true;
}

void PHOTO::VIEWS::RAMP::choose(Kind kind, Whole stop) {
  state().kind = kind;
  state().stop = stop;
  state().mix = HSV::mix(coloured(), state().mix);
}

void PHOTO::VIEWS::RAMP::remove() {
  Standing &now = state();
  if (STOPS::count(now.now.ramp, now.kind) <= STOPS::LEAST) return;
  auto [ramp, stop] = STOPS::removed(now.now.ramp, now.kind, now.stop);
  give(std::move(ramp));
  choose(now.kind, stop);
}

auto PHOTO::VIEWS::RAMP::coloured() -> Colour {
  const auto &[now, stops] = std::pair(state().stop, state().now.ramp.stops);
  if (state().kind != STOPS::COLOURS || now >= stops.size()) return {};
  const auto &[red, green, blue] = stops[now].colour;
  return {
    ::byte(red), ::byte(green), ::byte(blue), PHOTO::PALETTE::WHOLE};
}

void PHOTO::VIEWS::RAMP::colour(Colour colour) {
  Ramp ramp = state().now.ramp;
  if (state().kind != STOPS::COLOURS || state().stop >= ramp.stops.size())
    return;
  ramp.stops[state().stop].colour = {
    Float(colour.red) / ::FULL, Float(colour.green) / ::FULL,
    Float(colour.blue) / ::FULL};
  give(std::move(ramp));
  state().mix = HSV::mix(colour, state().mix);
}

void PHOTO::VIEWS::RAMP::colour(const HSV::Mix &mix) {
  colour(HSV::colour(mix, PHOTO::PALETTE::WHOLE));
  state().mix = mix;
}
