// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.auto.internal.hpp"
#include "recipe.tone.hpp"

namespace {
constexpr STRING::Hot LEVELS = "levels";
constexpr Float DARKEST = 0.7f, LIGHTEST = 1.4f;
}  // namespace

auto PHOTO::RECIPE::AUTO::levels(const std::array<Page, 4> &pages)
  -> SHEET::Values {
  const SHEET::Sheet &sheet = RECIPE::row(::LEVELS)->sheet;
  SHEET::Values values = SHEET::rest(sheet);
  for (Whole page = 0; page < pages.size(); ++page) {
    const auto put = [&](STRING::Hot field, Float value) {
      values[SHEET::place(sheet, SHEET::find(sheet, field), page, values)] =
        value;
    };
    put("black", Float(pages[page].ends.low));
    put("middle", pages[page].middle);
    put("white", Float(pages[page].ends.high));
  }
  return values;
}

auto PHOTO::RECIPE::AUTO::held(Float value, Float least, Float most) -> Float {
  return std::round(std::clamp(value, least, most) * 100.0f) / 100.0f;
}

auto PHOTO::RECIPE::AUTO::joined(const Count &count) -> Ends {
  Ends all{255, 0};
  for (Whole one = 0; one < LIGHT; ++one) {
    const auto [low, high] = ends(count.channels[one]);
    all = {std::min(all.low, low), std::max(all.high, high)};
  }
  return all;
}

auto PHOTO::RECIPE::AUTO::tone(const Count &count) -> SHEET::Values {
  const auto &[red, green, blue, light] = count.channels;
  return levels({Page{}, {ends(red)}, {ends(green)}, {ends(blue)}});
}

auto PHOTO::RECIPE::AUTO::contrast(const Count &count) -> SHEET::Values {
  return levels({Page{joined(count)}});
}

auto PHOTO::RECIPE::AUTO::colour(const Count &count) -> SHEET::Values {
  std::array<Page, 4> pages;
  std::array<Float, LIGHT> means{};
  for (Whole one = 0; one < LIGHT; ++one) {
    pages[one + 1].ends = ends(count.channels[one]);
    means[one] = stretched(count.channels[one], pages[one + 1].ends);
  }
  const Float grey = TONE::luminosity({means[0], means[1], means[2]});
  for (Whole one = 0; one < LIGHT; ++one)
    if (!flat(count.channels[one]))
      pages[one + 1].middle =
        held(std::sqrt(middle(means[one], grey)), ::DARKEST, ::LIGHTEST);
  return levels(pages);
}
