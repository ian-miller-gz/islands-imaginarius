// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "values.chart.hpp"
#include "values.curves.hand.hpp"

namespace PHOTO::VIEWS::VALUES::CURVES {

constexpr STRING::Hot BOARD = "curves.graph";
constexpr Float AIR = 5.0f;
constexpr Float NEAR = 8.0f;
constexpr Float ROOM = 16.0f;

struct Shown {
  Hold hold;
  Whole channel = 0;
  Knots line;
  Float in = 0, out = 0;
  Flag thrown = false;
  Knots first;
  Knot tone;
  Flag back = false;
};

auto shown(STRING::Hot page) -> Shown &;

auto line(const SHEET::Values &values, Whole channel) -> Knots;

auto stroke(const CHART::Hand &hand) -> Stroke;

auto picked(STRING::Hot page, Shown &shown, const Knots &now)
  -> std::optional<Stroke>;

auto typed(STRING::Hot page, Shown &shown, Knots &now) -> Told;

void lay(GFX::Pass &pass, const GFX::Viewport &place, const Standing &standing);

}  // namespace PHOTO::VIEWS::VALUES::CURVES
