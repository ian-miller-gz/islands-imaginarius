// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>

#include "values.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Row;
using PHOTO::PALETTE::Channel;
using PHOTO::PALETTE::Colour;

constexpr Whole PARTS = 4;

struct Lent {
  String page, id;
  Flag stands = false;
  std::optional<Colour> colour;
};
Lent lent;

auto standing(const Row &row) -> Colour {
  const Float *from = &VALUES::value(row);
  const auto part = [from](Whole at) {
    return Channel(std::lround(from[at]));
  };
  return {part(0), part(1), part(2), part(3)};
}

void put(const Row &row, Colour colour) {
  const Channel parts[PARTS] = {
    colour.red, colour.green, colour.blue, colour.alpha};
  std::ranges::copy(parts, &VALUES::value(row));
}

void raised(const Row &row) {
  ::lent = {row.page, row.id, true, {}};
  COLOUR::raise(
    {.kind = COLOUR::GIVEN,
     .at = {row.page, row.id},
     .colour = ::standing(row),
     .take = [](Colour colour) { ::lent.colour = colour; }});
}

auto mixes(const Row &row) -> Flag {
  return ::lent.stands && ::lent.id == row.id && ::lent.page == row.page;
}

auto mixed(const Row &row) -> VALUES::Told {
  const auto given = std::exchange(::lent.colour, {});
  const Flag other = given && *given != ::standing(row);
  if (other) ::put(row, *given);
  const Flag open = COLOUR::GET::standing() &&
                    COLOUR::GET::subject().kind == COLOUR::GIVEN;
  if (!open) return ::lent.stands = false, VALUES::SET;
  return other ? VALUES::PULLED : VALUES::STILL;
}

void emptied(const Row &row) {
  const STRING::Hot needs = VALUES::field(row).needs;
  if (*needs == '\0') return;
  const Flag none = SHEET::told(row.sheet, row.standing.values, needs) <= 0;
  GUI::set(
    row.document, (String(row.id) + ".none").c_str(), GUI::Visibility{none});
}

}  // namespace

auto PHOTO::VIEWS::VALUES::coloured(const Row &row) -> Told {
  const Told told = ::mixes(row) ? ::mixed(row) : STILL;
  if (pressed(row, row.id)) ::raised(row);
  GUI::set(
    row.document, (String(row.id) + ".ink").c_str(),
    CELLS::coloured(::standing(row)));
  ::emptied(row);
  return told;
}

auto PHOTO::VIEWS::VALUES::mixing(STRING::Hot page) -> Flag {
  return ::lent.stands && ::lent.page == page;
}
