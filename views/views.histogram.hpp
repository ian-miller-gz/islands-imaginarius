// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../recipe.hpp"
#include "../sheet.hpp"

namespace PHOTO::VIEWS::HISTOGRAM {

constexpr STRING::Hot NAME = "histogram", GRAPH = "histogram.graph";

enum View { COLOURS, RGB, RED, GREEN, BLUE, LUMINOSITY };

auto sheet() -> const SHEET::Sheet &;

auto channel(const RECIPE::Count &count, View view) -> std::array<Whole, 256>;

auto level() -> Whole;

}  // namespace PHOTO::VIEWS::HISTOGRAM
