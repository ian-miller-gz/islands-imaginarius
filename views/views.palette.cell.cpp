// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.palette.cell.hpp"

#include <algorithm>
#include <format>

#include "views.palette.hpp"

auto PHOTO::VIEWS::PALETTE::GET::cell(Whole swatch) -> const String & {
  static String id;
  const Whole row = swatch / PHOTO::PALETTE::ACROSS;
  const Whole first = GUI::GET::first(page(), LIST);
  id = std::format(
    "{}.{}{}{}", LIST, row - std::min(first, row), CELL,
    swatch % PHOTO::PALETTE::ACROSS);
  return id;
}
