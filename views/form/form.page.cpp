// SPDX-License-Identifier: AGPL-3.0-or-later
#include "form.page.hpp"

#include <algorithm>

namespace {
constexpr STRING::Hot HEAD = "panel ";
}  // namespace

auto PHOTO::VIEWS::FORM::page(
  const SHEET::Sheet &sheet, const SHEET::Text &text) -> String {
  String made = SHEET::page(sheet, {.foot = true}, text);
  const String named = String(::HEAD) + sheet.name + " ";
  const Whole at = made.find(named);
  if (at != String::npos)
    made.replace(at, named.size(), String(::HEAD) + PANEL + " ");
  return made;
}

auto PHOTO::VIEWS::FORM::first(const SHEET::Sheet &sheet) -> String {
  const auto at =
    std::ranges::find(sheet.fields, SHEET::NUMBER, &SHEET::Field::kind);
  return at == sheet.fields.end() ? String()
                                  : String(sheet.name) + "." + at->id;
}
