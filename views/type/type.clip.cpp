// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.hpp"

namespace {
using namespace PHOTO;
using INPUT::KEYS::Event;

constexpr auto TEXT = INPUT::KEYS::TEXT;

auto letter(const Event &event, Char sign) -> Flag {
  return event.action == ::TEXT && event.control && !event.alt &&
         (event.codepoint | 32) == (Whole(sign) | 32);
}

auto pasted() -> String {
  String words = INPUT::CLIPBOARD::read();
  for (Whole at = 0; (at = words.find("\r\n", at)) != String::npos;)
    words.erase(at, 1);
  std::ranges::replace(words, '\r', '\n');
  std::ranges::replace(words, '\t', ' ');
  return words;
}

}  // namespace

auto PHOTO::VIEWS::TYPING::clipped(const Event &event) -> Flag {
  Edit &edit = act().edit;
  if (::letter(event, 'V')) return put(edit, ::pasted()), true;
  const Flag cuts = ::letter(event, 'X');
  if (!cuts && !::letter(event, 'C')) return false;
  const auto [first, last] = chosen(edit.now);
  if (first == last) return true;
  INPUT::CLIPBOARD::write(edit.now.words.substr(first, last - first));
  if (cuts) put(edit, "");
  return true;
}
