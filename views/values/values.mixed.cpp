// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "values.mixed.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::VALUES;
using MIXED::Heights;
using RECIPE::CHART::Box;

constexpr Whole LEVELS = 256;

auto tallest(const Heights &heights, Float at, Float wide) -> Float {
  const auto level = [wide](Float place) {
    return Whole(std::clamp(place / wide * Float(::LEVELS), 0.0f, 255.0f));
  };
  const Whole from = level(at), to = std::max(level(at + 1), from + 1);
  Float most = 0;
  for (Whole one = from; one < to; ++one) most = std::max(most, heights[one]);
  return most;
}

}  // namespace

auto PHOTO::VIEWS::VALUES::MIXED::heights(const RECIPE::Count &count)
  -> std::array<Heights, 3> {
  Whole most = 0;
  for (Whole one = 0; one < 3; ++one)
    for (Whole level = 1; level + 1 < ::LEVELS; ++level)
      most = std::max(most, count.channels[one][level]);
  for (Whole one = 0; one < 3 && most == 0; ++one)
    most = std::max(count.channels[one].front(), count.channels[one].back());
  std::array<Heights, 3> made{};
  if (most == 0) return made;
  for (Whole one = 0; one < 3; ++one)
    for (Whole level = 0; level < ::LEVELS; ++level)
      made[one][level] =
        std::min(Float(count.channels[one][level]) / Float(most), 1.0f);
  return made;
}

auto PHOTO::VIEWS::VALUES::MIXED::inks(
  const std::array<PICTURE::Colour, 3> &own, PICTURE::Colour all) -> Inks {
  Inks made{};
  for (Whole set = 1; set + 1 < made.size(); ++set) {
    PICTURE::Colour &ink = made[set];
    for (Whole one = 0; one < own.size(); ++one)
      if ((set >> one & 1) != 0)
        ink = {
          std::max(ink.red, own[one].red), std::max(ink.green, own[one].green),
          std::max(ink.blue, own[one].blue),
          std::max(ink.alpha, own[one].alpha)};
  }
  made.back() = all;
  return made;
}

void PHOTO::VIEWS::VALUES::MIXED::columns(
  RECIPE::CHART::Image &image, const Box &box,
  const std::array<Heights, 3> &heights, const Inks &inks) {
  const Whole wide = Whole(std::max(box.w, 0.0f));
  for (Whole x = 0; x < wide; ++x) {
    std::array<std::pair<Float, Whole>, 3> tops;
    for (Whole one = 0; one < tops.size(); ++one)
      tops[one] = {::tallest(heights[one], Float(x), box.w), Whole{1} << one};
    std::ranges::sort(tops);
    Whole set = 7;
    Float foot = box.y + box.h;
    for (const auto &[part, bit] : tops) {
      const Float top = std::round(box.y + box.h - part * box.h);
      if (top < foot)
        RECIPE::CHART::filled(
          image, {box.x + Float(x), top, 1, foot - top}, inks[set]);
      foot = std::min(foot, top);
      set &= ~bit;
    }
  }
}
