// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "layers.internal.hpp"

auto PHOTO::VIEWS::LAYERS::GET::seat(Whole place) -> String {
  return std::format("{}.{}", LIST, place);
}

auto PHOTO::VIEWS::LAYERS::GET::row(Float y) -> Whole {
  const GUI::Handle page = GET::page();
  const Whole first = GUI::GET::first(page, LIST);
  const Whole last =
    std::min(first + GUI::GET::window(page, LIST), GUI::GET::rows(page, LIST));
  if (last <= first) return first;
  const Float step = GUI::GET::pitch(page, LIST) + GUI::GET::pad(page, LIST);
  const Float down = (y - GUI::GET::origin(page, LIST).y) / step;
  const Float most = Float(last - first - 1);
  return first + Whole(std::clamp(std::floor(down), 0.0f, most));
}
