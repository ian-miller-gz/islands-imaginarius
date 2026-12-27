// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <string_view>
#include <utility>

#include "find.internal.hpp"

namespace {

constexpr Char BLANK = ' ';
constexpr STRING::Hot AND = " and ";

constexpr std::string_view PLAIN =
  "aaaaaaaceeeeiiiidnooooo ouuuuyts"
  "aaaaaaaceeeeiiiidnooooo ouuuuyty"
  "aaaaaaccccccccddddeeeeeeeeeegggggggghhhhiiiiiiiiiiiijjkkk"
  "llllllllllnnnnnnnnnoooooooorrrrrrssssssss"
  "ttttttuuuuuuuuuuuuwwyyyzzzzzzs";
constexpr Whole FIRST = 0xC0;
static_assert(::FIRST + ::PLAIN.size() == 0x180);

constexpr std::array<std::pair<Whole, STRING::Hot>, 7> DOUBLE = {
  {{0xC6, "ae"},
   {0xE6, "ae"},
   {0xDF, "ss"},
   {0xDE, "th"},
   {0xFE, "th"},
   {0x152, "oe"},
   {0x153, "oe"}}};

auto within(Whole code, Whole first, Whole last) -> Flag {
  return code >= first && code <= last;
}

auto silent(Whole code) -> Flag {
  return code == '\'' || code == 0x2019 || ::within(code, 0x300, 0x36F);
}

auto ascii(Whole code) -> Char {
  if (::within(code, 'A', 'Z')) return Char(code + 'a' - 'A');
  if (::within(code, 'a', 'z') || ::within(code, '0', '9')) return Char(code);
  return ::BLANK;
}

auto lowered(Whole code) -> Whole {
  if (::within(code, 0x391, 0x3A9) || ::within(code, 0x410, 0x42F))
    return code + 0x20;
  return ::within(code, 0x400, 0x40F) ? code + 0x50 : code;
}

auto plain(Whole code) -> String {
  if (::silent(code)) return "";
  if (code == '&') return ::AND;
  if (code < 0x80) return {::ascii(code)};
  if (code < ::FIRST || ::within(code, 0x2000, 0x206F)) return {::BLANK};
  for (const auto &[sign, letters] : ::DOUBLE)
    if (sign == code) return letters;
  if (code < ::FIRST + ::PLAIN.size()) return {::PLAIN[code - ::FIRST]};
  return UNICODE::encode(::lowered(code));
}

}  // namespace

auto PHOTO::FIND::folded(const String &text) -> String {
  String all;
  for (Whole at = 0; at < text.size();)
    for (const Char sign : ::plain(UNICODE::decode(text, at)))
      if (sign != ::BLANK || (!all.empty() && all.back() != ::BLANK))
        all += sign;
  if (!all.empty() && all.back() == ::BLANK) all.pop_back();
  return all;
}
