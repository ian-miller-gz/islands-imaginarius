// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "values.chart.hpp"

namespace PHOTO::VIEWS::VALUES::HISTOGRAM {

constexpr Float ROW = 16.0f;
constexpr Float AIR = 7.0f;
constexpr Float SIDE = 12.0f;

struct Look {
  Whole channel = 3;
  STRING::Hot ink = "";
  RECIPE::CHART::Span lit;
  std::array<Float, 3> handles{};
  Whole from = 0, count = 3;
  Float foot = 0;
};

auto along(const CHART::Hand &hand) -> Float;

void lay(
  GFX::Pass &pass, const GFX::Viewport &place, const Look &look, Whole stamp,
  const COUNTED::Answer &answer, const CHART::Paint &under = {});

auto grip(const CHART::Hand &hand, Float place) -> Float;

}  // namespace PHOTO::VIEWS::VALUES::HISTOGRAM
