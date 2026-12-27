// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.hpp"

namespace PHOTO::SHEET {

constexpr Whole STOPS = 64;

auto times(const Sheet &sheet, const Field &field) -> Whole;

auto length(const Field &field, const Values &values, Whole at) -> Whole;

auto rested(const Field &field, Whole page) -> Values;

auto taken(const Field &field, const Values &values, Whole at) -> Values;

}  // namespace PHOTO::SHEET
