// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../recipe.hpp"

namespace PHOTO::VIEWS::ADJUST {

auto lay(Whole document, const String &recipe, SHEET::Values values = {})
  -> Flag;

auto add(Whole document, const String &recipe, SHEET::Values values = {})
  -> Flag;

auto listed() -> Vector<const RECIPE::Row *>;

}  // namespace PHOTO::VIEWS::ADJUST
