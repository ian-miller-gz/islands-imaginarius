// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "keys.read.hpp"

namespace {
using namespace PHOTO::KEYS;
namespace NATIVE = INPUT::KEYS;

constexpr std::string_view SIGNS = "0=-[];'";

auto letter(Whole code) -> Flag { return code >= 'A' && code <= 'Z'; }

auto capital(Whole code) -> Whole {
  return code >= 'a' && code <= 'z' ? code - 'a' + 'A' : code;
}

auto sign(Whole code) -> Flag {
  return code != 0 && code < NATIVE::FUNCTION && ::SIGNS.contains(Char(code));
}

auto foreign(Whole code) -> Flag {
  constexpr Whole GREEK = 0x370, SIGNS = 0x2000, FIRST = 0x1E00, LAST = 0x1EFF;
  return code >= GREEK && code < SIGNS && (code < FIRST || code > LAST);
}

auto placed(const Heard &heard) -> NATIVE::Event {
  NATIVE::Event event = heard.event;
  if (event.action != NATIVE::TEXT || event.control) return event;
  if (!::foreign(event.codepoint) || !::letter(heard.down)) return event;
  event.codepoint = heard.down + (heard.now.shift ? 0 : 'a' - 'A');
  return event;
}

auto told(const NATIVE::Event &event, const INPUT::Chord &now)
  -> std::optional<Chord> {
  if (event.action == NATIVE::ERASE && (now.control || now.alt))
    return Chord{NATIVE::DELETE, 0, now.control, now.shift, now.alt};
  if (event.action == NATIVE::ENTER || event.action == NATIVE::ERASE)
    return Chord{.action = event.action};
  const Flag lettered = event.control && ::letter(::capital(event.codepoint));
  if (event.alt && !alted(event.action) && !lettered) return {};
  return Chord{
    event.action, event.codepoint, event.control, event.shift, event.alt};
}

}  // namespace

auto PHOTO::KEYS::alted(INPUT::KEYS::Action action) -> Flag {
  return action >= NATIVE::LEFT && action <= NATIVE::HOTKEY;
}

auto PHOTO::KEYS::summons(const Chord &chord) -> Flag {
  return chord.alt && !chord.control && chord.action == NATIVE::TEXT;
}

auto PHOTO::KEYS::stated(const INPUT::KEYS::Event &event) -> Flag {
  return event.action != NATIVE::TEXT || event.codepoint != 0;
}

auto PHOTO::KEYS::read(const Heard &heard) -> std::optional<Chord> {
  const NATIVE::Event event = ::placed(heard);
  const Whole down = heard.down;
  const INPUT::Chord &now = heard.now;
  if (stated(event)) return ::told(event, now);
  if (down > NATIVE::FUNCTION)
    return Chord{.action = NATIVE::HOTKEY, .code = down - NATIVE::FUNCTION};
  if (!heard.free) return {};
  if (now.control == now.alt) return {};
  if (::sign(down) && now.control) return Chord{.code = down, .control = true};
  if (::letter(down) && now.alt) return Chord{.code = down, .alt = true};
  return {};
}
