// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.chart.hpp"

#include <algorithm>
#include <cmath>

#include "recipe.chart.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using CHART::Box;
using CHART::Image;

constexpr Whole LEVELS = 256;

auto covered(Float at, Float from, Float to) -> Float {
  return std::clamp(std::min(at + 1, to) - std::max(at, from), 0.0f, 1.0f);
}

auto tallest(
  const std::array<Float, 256> &heights, const CHART::Span &span, Float from,
  Float to) -> Float {
  const auto level = [](Float part) {
    return Whole(std::clamp(part * Float(::LEVELS), 0.0f, 255.0f));
  };
  Float most = 0;
  const Whole first = level(from), end = std::max(level(to), first + 1);
  for (Whole one = first; one < end; ++one)
    if (one >= span.from && one < span.to) most = std::max(most, heights[one]);
  return most;
}

}  // namespace

auto PHOTO::RECIPE::CHART::image(PICTURE::Size size) -> Image {
  return {size, Vector<PICTURE::Colour>(size.w * size.h)};
}

auto PHOTO::RECIPE::CHART::touched(const Image &image, const Box &box)
  -> Touched {
  const auto held = [](Float at, Whole side) {
    return Whole(std::clamp(at, 0.0f, Float(side)));
  };
  return {
    held(std::floor(box.x), image.size.w),
    held(std::floor(box.y), image.size.h),
    held(std::ceil(box.x + box.w), image.size.w),
    held(std::ceil(box.y + box.h), image.size.h)};
}

void PHOTO::RECIPE::CHART::laid(
  Image &image, Whole x, Whole y, PICTURE::Colour ink, Float part) {
  ink.alpha = PICTURE::Channel(std::llround(Float(ink.alpha) * part));
  PICTURE::Colour &under = image.pixels[y * image.size.w + x];
  if (ink.alpha > 0) under = PICTURE::over(ink, under);
}

void PHOTO::RECIPE::CHART::filled(
  Image &image, const Box &box, PICTURE::Colour ink) {
  const auto [west, north, east, south] = touched(image, box);
  for (Whole y = north; y < south; ++y)
    for (Whole x = west; x < east; ++x)
      laid(
        image, x, y, ink,
        ::covered(Float(x), box.x, box.x + box.w) *
          ::covered(Float(y), box.y, box.y + box.h));
}

void PHOTO::RECIPE::CHART::columns(
  Image &image, const Box &box, const std::array<Float, 256> &heights,
  PICTURE::Colour ink, const Span &span) {
  const Float foot = box.y + box.h;
  const auto [west, north, east, south] = touched(image, box);
  for (Whole x = west; x < east; ++x) {
    const Float from = (Float(x) - box.x) / box.w;
    const Float high = ::tallest(heights, span, from, from + 1 / box.w);
    filled(image, {Float(x), foot - high * box.h, 1, high * box.h}, ink);
  }
}

void PHOTO::RECIPE::CHART::grid(
  Image &image, const Box &box, Whole parts, PICTURE::Colour ink) {
  for (Whole one = 1; one < parts; ++one) {
    const Float part = Float(one) / Float(parts);
    filled(image, {std::round(box.x + part * box.w), box.y, 1, box.h}, ink);
    filled(image, {box.x, std::round(box.y + part * box.h), box.w, 1}, ink);
  }
}
