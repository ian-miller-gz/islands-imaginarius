// SPDX-License-Identifier: AGPL-3.0-or-later
#include "form.tail.hpp"

#include <string_view>
#include <utility>

namespace {
using namespace PHOTO;

constexpr std::string_view INK = "ink", GROUND = "ground", CHANCE = "chance";

auto hidden(const SHEET::Field &field) -> Flag {
  const std::string_view id = field.id;
  return id == ::INK || id == ::GROUND || id == ::CHANCE;
}

void add(SHEET::Values &values, const PALETTE::Colour &colour) {
  for (const auto part :
       {colour.red, colour.green, colour.blue, PALETTE::WHOLE})
    values.push_back(Float(part));
}

}  // namespace

auto PHOTO::VIEWS::FORM::shown(const SHEET::Sheet &sheet) -> SHEET::Sheet {
  SHEET::Sheet made = sheet;
  while (!made.fields.empty() && ::hidden(made.fields.back()))
    made.fields.pop_back();
  return made;
}

auto PHOTO::VIEWS::FORM::filled(
  const SHEET::Sheet &sheet, SHEET::Values values, const Given &given)
  -> SHEET::Values {
  const SHEET::Sheet seen = shown(sheet);
  const Whole count = seen.fields.size();
  values = SHEET::held(seen, std::move(values));
  values.resize(SHEET::place(seen, count, 0, values));
  for (Whole at = count; at < sheet.fields.size(); ++at) {
    const std::string_view id = sheet.fields[at].id;
    if (id == ::CHANCE)
      values.push_back(Float(given.chance));
    else
      ::add(values, id == ::INK ? given.ink : given.ground);
  }
  return SHEET::held(sheet, std::move(values));
}

auto PHOTO::VIEWS::FORM::renewed(
  const SHEET::Sheet &sheet, SHEET::Values values, Whole chance)
  -> SHEET::Values {
  const Whole field = SHEET::find(sheet, ::CHANCE);
  if (field == PHOTO::NONE) return values;
  const Whole at = SHEET::place(sheet, field, 0, values);
  if (at < values.size()) values[at] = Float(chance);
  return SHEET::held(sheet, std::move(values));
}
