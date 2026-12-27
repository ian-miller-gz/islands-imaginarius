// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "find.hpp"

namespace {

constexpr STRING::Hot APART = ", ";

}  // namespace

auto PHOTO::VIEWS::FIND::path(std::string_view menu) -> String {
  for (const BAR::Word &word : BAR::WORDS)
    if (menu == word.menu) return PHOTO::TEXT::get(word.button);
  for (const MENU::Row &row : MENU::GET::filed()) {
    if (menu != row.leads) continue;
    const String over = path(row.menu);
    return over.empty() ? over : over + ::APART + PHOTO::TEXT::get(row.id);
  }
  return {};
}
