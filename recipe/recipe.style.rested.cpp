// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "recipe.style.hpp"

namespace {
using namespace PHOTO;

constexpr Float USUAL = 1000;
constexpr STRING::Hot LENGTHS[] = {"distance", "size", "width"};

void stretched(const SHEET::Sheet &sheet, SHEET::Values &values, Float by) {
  for (const STRING::Hot length : ::LENGTHS)
    if (const Whole at = SHEET::find(sheet, length); at != PHOTO::NONE) {
      Float &value = values[SHEET::place(sheet, at, 0, values)];
      value = std::round(value * by);
    }
}

}  // namespace

auto PHOTO::RECIPE::STYLE::rested(const SHEET::Sheet &sheet, PICTURE::Size size)
  -> SHEET::Values {
  SHEET::Values values = SHEET::rest(sheet);
  const Float times = std::max(1.0f, Float(std::max(size.w, size.h)) / ::USUAL);
  ::stretched(sheet, values, times);
  return SHEET::held(sheet, std::move(values));
}

auto PHOTO::RECIPE::STYLE::scaled(Vector<PICTURE::Rule> effects, Float by)
  -> Vector<PICTURE::Rule> {
  if (by == 1.0f) return effects;
  for (PICTURE::Rule &rule : effects) {
    const RECIPE::Row *known = RECIPE::row(rule->name);
    if (known == nullptr) continue;
    SHEET::Values values = rule->values;
    ::stretched(known->sheet, values, by);
    rule = RECIPE::made(rule->name, std::move(values));
  }
  return effects;
}
