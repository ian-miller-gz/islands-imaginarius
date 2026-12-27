// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dress.hpp"

#include <string_view>

namespace {
using namespace PHOTO;
using DRESS::Shade;
using DRESS::State;

constexpr std::string_view KEY = "theme";
constexpr std::string_view APART = " \t#";
constexpr Char END = '\n';
constexpr STRING::Hot NAMES[] = {"light", "dark", "none"};

}  // namespace

auto PHOTO::DRESS::named(Shade shade) -> STRING::Hot { return ::NAMES[shade]; }

auto PHOTO::DRESS::shaded(const String &name) -> Shade {
  for (const Shade shade : {LIGHT, DARK})
    if (name == named(shade)) return shade;
  return UNKNOWN;
}

auto PHOTO::DRESS::read(const String &text) -> Shade {
  Shade said = UNKNOWN;
  String key, value;
  for (const String &line : STRING::split(text, ::END)) {
    if (line.empty() || ::APART.contains(line.front())) continue;
    if (STRING::pair(line, key, value) && key == ::KEY) said = shaded(value);
  }
  return said;
}

auto PHOTO::DRESS::opened(State state) -> State {
  const Shade followed = state.launcher == UNKNOWN ? LIGHT : state.launcher;
  state.worn = state.own ? state.kept : followed;
  return state;
}

auto PHOTO::DRESS::launched(State state, Shade said) -> State {
  if (said == UNKNOWN || said == state.launcher) return state;
  state.launcher = said;
  return state.own ? state : opened(state);
}

auto PHOTO::DRESS::toggled(State state, Shade now) -> State {
  state.worn = now;
  if (state.own) state.kept = now;
  return state;
}

auto PHOTO::DRESS::chosen(State state, Shade shade) -> State {
  state.own = true;
  return toggled(state, shade);
}

auto PHOTO::DRESS::followed(State state) -> State {
  state.own = false;
  return opened(state);
}
