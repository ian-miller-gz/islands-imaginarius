// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <utility>

#include "../recipe.hpp"

namespace PHOTO::COMMANDS {

using Fields = Vector<std::pair<String, String>>;

auto paired(const Vector<String> &said, Whole first) -> Fields;

auto told(PICTURE::Rule rule, const Fields &fields) -> PICTURE::Rule;

auto stated(const PICTURE::Recipe &recipe, const SHEET::Field &field) -> String;

}  // namespace PHOTO::COMMANDS
