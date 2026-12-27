// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "zoom", SCALES = "/%";
constexpr STRING::Hot ZOOMS =
  "zoom <scale>[%] | <n>/<n> | in | out | fit | fill";
constexpr STRING::Hot PAN = "pan", PANS = "pan <x> <y> [<frames>]";
constexpr STRING::Hot WHOLE = "/1";
constexpr Whole PLACED = 3;

struct Going {
  Whole region = 0;
  VIEWPORT::Point by;
  Whole frames = 0;
};
Going going;

auto region(SHELL::Session &session) -> Whole {
  const Whole one = SPLIT::GET::focus();
  if (PRESS::GET::shown(one)) return one;
  COMMANDS::refused(session, "no picture");
  return NONE;
}

template <auto ACT>
void acted(SHELL::Session &session) {
  if (!ACT()) COMMANDS::refused(session, "no picture");
}

void zoomed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != 2) return COMMANDS::refused(session, ::ZOOMS);
  const Flag plain = said[1].find_first_of(::SCALES) == String::npos;
  const auto wanted = VIEWPORT::scaled(said[1] + (plain ? ::WHOLE : ""));
  if (!wanted) return COMMANDS::refused(session, ::ZOOMS);
  if (const Whole one = ::region(session); one != NONE)
    VIEWPORTS::zoom(one, *wanted);
}

void panned(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::PLACED) return COMMANDS::refused(session, ::PANS);
  const Whole one = ::region(session);
  if (one == NONE) return;
  ::going = {
    one,
    {STRING::number<Float>(said[1]), STRING::number<Float>(said[2])},
    said.size() > ::PLACED ? STRING::number<Whole>(said[::PLACED]) : 1};
}

void gone() {
  if (::going.frames == 0) return;
  --::going.frames;
  VIEWPORTS::pan(::going.region, ::going.by);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::PAN, .stage = TURN, .turn = ::gone}) &&
  COMMANDS::offer({::NAME, "", ::ZOOMS, ::zoomed}) &&
  COMMANDS::offer(
    {::NAME, "in", ::ZOOMS, ::acted<[] { return ZOOM::step(1); }>}) &&
  COMMANDS::offer(
    {::NAME, "out", ::ZOOMS, ::acted<[] { return ZOOM::step(-1); }>}) &&
  COMMANDS::offer({::NAME, "fit", ::ZOOMS, ::acted<ZOOM::fit>}) &&
  COMMANDS::offer({::NAME, "fill", ::ZOOMS, ::acted<ZOOM::fill>}) &&
  COMMANDS::offer({::PAN, "", ::PANS, ::panned});

}  // namespace
