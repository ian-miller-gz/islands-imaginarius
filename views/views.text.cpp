// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../text.hpp"
#include "views.hearing.hpp"
#include "views.text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr std::string_view HINT = ".hint";
constexpr STRING::Hot KEY = ".key", HOLED = " ({})";
constexpr Char GAP = ' ';

auto struck(const String &control) -> String {
  const String id = control + ::KEY;
  if (!PHOTO::TEXT::stated(id)) return {};
  const String &named = PHOTO::TEXT::get(id);
  const Whole gap = named.find(::GAP);
  return HEARING::spelled(named.substr(0, gap), named.substr(gap + 1));
}

auto filled(const String &id, const String &text) -> String {
  if (!id.ends_with(::HINT)) return text;
  return VIEWS::TEXT::told(
    id, ::struck(id.substr(0, id.size() - ::HINT.size())));
}

}  // namespace

void PHOTO::VIEWS::TEXT::lay(GUI::Handle page) {
  if (page == GUI::NONE) return;
  for (const auto &[id, text] : PHOTO::TEXT::GET::rows())
    GUI::set(page, id.c_str(), GUI::Text{::filled(id, text)});
}

auto PHOTO::VIEWS::TEXT::told(const String &id, const String &key) -> String {
  const String &text = PHOTO::TEXT::get(id);
  const Whole hole = text.find(::HOLED);
  if (hole == String::npos) return text;
  return key.empty() ? text.substr(0, hole) : PHOTO::TEXT::fill(id, {key});
}

auto PHOTO::VIEWS::TEXT::said(const String &id) -> String {
  return PHOTO::TEXT::stated(id) ? ::filled(id, PHOTO::TEXT::get(id)) : id;
}
