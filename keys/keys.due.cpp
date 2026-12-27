// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.read.hpp"

namespace {
using namespace PHOTO::KEYS;
namespace NATIVE = INPUT::KEYS;

constexpr Float WAIT = 0.05f, REST = 0.4f, APART = 0.05f;

auto lettered(const NATIVE::Event &event) -> Flag {
  return event.action == NATIVE::TEXT && event.codepoint != 0 && !event.control;
}

}  // namespace

auto PHOTO::KEYS::due(Lone &lone, const Heard &heard, const Beat &beat) -> Due {
  if (::lettered(heard.event) || !heard.free) lone = {};
  const Heard alone{.down = heard.down, .free = heard.free, .now = heard.now};
  const std::optional<Chord> chord = read(alone);
  const Flag begun = chord && chord->action == NATIVE::TEXT;
  if (begun && !stated(heard.event))
    lone = {.code = heard.down, .now = heard.now, .next = beat.now + ::WAIT};
  if (lone.told && !beat.held && !begun) lone = {};
  if (lone.code == 0 || stated(heard.event) || beat.now < lone.next) return {};
  const Due due = {read({.down = lone.code, .now = lone.now}), lone.told};
  lone.next = beat.now + (lone.told ? ::APART : ::REST);
  lone.told = true;
  return due;
}
