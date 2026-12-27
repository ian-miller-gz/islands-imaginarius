// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.curves.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot NAME = "curves", PAGES[] = {FORM::NAME, PROPERTY::NAME};
constexpr Float FAR = 10;

struct Step {
  NATIVE::Action action;
  Float in, out;
};
constexpr Step STEPS[] = {
  {NATIVE::LEFT, -1, 0},
  {NATIVE::RIGHT, 1, 0},
  {NATIVE::UP, 0, 1},
  {NATIVE::DOWN, 0, -1}};

auto over(STRING::Hot name) -> Flag {
  const GUI::Handle page = FACE::GET::page(name);
  if (page == GUI::NONE || FACE::GET::over() != page) return false;
  const STRING::Hot graph = CURVES::BOARD;
  if (const String hover = GUI::GET::hover(page); !hover.empty())
    return hover == graph;
  const auto [x, y] = GUI::GET::spot(page);
  const auto [west, north] = GUI::GET::origin(page, graph);
  const auto [w, h] = GUI::GET::measured(page, graph);
  return x >= west && x < west + w && y >= north && y < north + h;
}

auto moved(CURVES::Shown &shown, const KEYS::Chord &struck) -> Flag {
  if (struck.control || struck.alt) return false;
  shown.thrown =
    struck.action == NATIVE::DELETE || struck.action == NATIVE::ERASE;
  for (const auto &[action, in, out] : ::STEPS)
    if (struck.action == action) {
      shown.in = struck.shift ? in * ::FAR : in;
      shown.out = struck.shift ? out * ::FAR : out;
      return true;
    }
  return shown.thrown;
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (!typing().id.empty()) return HEARING::PASSED;
  for (const STRING::Hot page : ::PAGES)
    if (::over(page) && CURVES::shown(page).hold.knot != NONE)
      return ::moved(CURVES::shown(page), struck) ? HEARING::TAKEN
                                                  : HEARING::PASSED;
  return HEARING::PASSED;
}

const Flag filed = HEARING::offer(
  HEARING::Gate{.name = ::NAME, .rank = HEARING::CELL, .hear = ::heard});

}  // namespace
