// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../recipe.hpp"

namespace PHOTO::COMMANDS::RECIPES {

auto read(const RECIPE::Row &row, const Vector<String> &said, Whole first)
  -> std::optional<SHEET::Values>;

auto stated(const RECIPE::Row &row) -> String;

auto apply(PICTURE::Rule rule, const String &act) -> Flag;

auto work(const String &name) -> String;

}  // namespace PHOTO::COMMANDS::RECIPES
