// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "../../recipe.hpp"
#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr std::pair<std::string_view, STRING::Hot> KEYED[] = {
  {"invert", "Invert"},         {"desaturate", "Desaturate"},
  {"levels", "Levels"},         {"curves", "Curves"},
  {"hue", "Hue/Saturation"},    {"balance", "Colour balance"},
  {"auto.tone", "Auto tone"},   {"auto.colour", "Auto colour"},
  {"grey", "Black & white"},    {"auto.contrast", "Auto contrast"}};

auto keyed(std::string_view name) -> STRING::Hot {
  for (const auto &[recipe, act] : ::KEYED)
    if (recipe == name) return act;
  return "";
}

auto ready(const SHEET::Sheet &sheet) -> Flag {
  for (Whole at = 0; at < sheet.fields.size(); ++at)
    if (
      sheet.fields[at].kind == SHEET::CURVE &&
      VALUES::GET::board(sheet, at) == nullptr)
      return false;
  return true;
}

void offered(const RECIPE::Row &row) {
  if (*row.menu == '\0' || !::ready(row.sheet)) return;
  static_cast<void>(FORM::offer(
    FORM::Form{
      .sheet = row.sheet,
      .use = row.use == RECIPE::ADJUST ? FORM::ADJUSTMENT : FORM::FILTER,
      .menu = row.menu,
      .rank = row.rank,
      .key = ::keyed(row.sheet.name)}));
}

void turned() {
  static Flag filed = false;
  if (!std::exchange(filed, true))
    std::ranges::for_each(RECIPE::rows(), ::offered);
}

const Flag filed =
  VIEWS::offer(Turn{.name = "form.recipes", .stage = HEAD, .turn = ::turned});

}  // namespace
