// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.histogram.hpp"

#include <algorithm>

#include "views.face.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole LEVELS = 256, COLOURED = 3;
constexpr Float EDGE = 1.0f, DEEP = 72.0f;

}  // namespace

auto PHOTO::VIEWS::HISTOGRAM::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet one{
    .name = NAME,
    .title = "dock.histogram",
    .fields = {
      {.id = "channel",
       .kind = SHEET::CHOICE,
       .words = {"colours", "rgb", "red", "green", "blue", "luminosity"}},
      {.id = "graph", .kind = SHEET::BOARD, .deep = ::DEEP}}};
  return one;
}

auto PHOTO::VIEWS::HISTOGRAM::channel(const RECIPE::Count &count, View view)
  -> std::array<Whole, 256> {
  if (view >= RED) return count.channels[view - RED];
  std::array<Whole, 256> sum{};
  for (Whole one = 0; one < ::COLOURED; ++one)
    for (Whole level = 0; level < sum.size(); ++level)
      sum[level] += count.channels[one][level];
  return sum;
}

auto PHOTO::VIEWS::HISTOGRAM::level() -> Whole {
  const GUI::Handle page = FACE::GET::page(NAME);
  if (page == GUI::NONE || FACE::GET::over() != page) return NONE;
  const auto [x, y] = GUI::GET::spot(page);
  const auto [west, north] = GUI::GET::origin(page, GRAPH);
  const auto [w, h] = GUI::GET::measured(page, GRAPH);
  if (x < west || x >= west + w || y < north || y >= north + h) return NONE;
  const Float part = (x - west - ::EDGE) / std::max(w - ::EDGE * 2, 1.0f);
  return Whole(std::clamp(part * Float(::LEVELS), 0.0f, 255.0f));
}
