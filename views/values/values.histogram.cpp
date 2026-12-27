// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.histogram.hpp"

#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
namespace DRAWN = PHOTO::RECIPE::CHART;
using HISTOGRAM::Look;

constexpr STRING::Hot NAME = "histogram", PAPER = "paper", INK = "ink";
constexpr STRING::Hot GHOST = "chart.ghost", GRID = "chart.grid";
constexpr PICTURE::Colour TONES[] = {
  {0, 0, 0, 255}, {128, 128, 128, 255}, {255, 255, 255, 255}};
constexpr Float TOP = 3.0f;

void ground(DRAWN::Image &image, const DRAWN::Box &box, Float unit) {
  const Float edge = std::max(1.0f, std::floor(unit));
  DRAWN::filled(image, box, CHART::ink(::GRID));
  const DRAWN::Box in{
    box.x + edge, box.y + edge, box.w - edge * 2, box.h - edge * 2};
  DRAWN::filled(image, in, CHART::ink(::PAPER));
  DRAWN::grid(image, in, 4, CHART::ink(::GRID));
}

void columns(
  DRAWN::Image &image, const DRAWN::Box &box, const Look &look,
  const RECIPE::Count &count) {
  const auto heights = RECIPE::heights(count.channels[look.channel]);
  const PICTURE::Colour faint = CHART::ink(::GHOST);
  const auto &[from, to] = look.lit;
  DRAWN::columns(image, box, heights, faint, {0, from});
  DRAWN::columns(image, box, heights, faint, {to, 256});
  DRAWN::columns(image, box, heights, CHART::ink(look.ink), look.lit);
}

void painted(
  DRAWN::Image &image, Float unit, const Look &look,
  const RECIPE::Count *count) {
  const Float wide = Float(image.size.w);
  const Float deep = Float(image.size.h) - std::round(look.foot * unit);
  const Float air = std::round(HISTOGRAM::AIR * unit);
  const Float foot = deep - std::round(HISTOGRAM::ROW * unit);
  ::ground(image, {0, 0, wide, foot}, unit);
  const Float top = ::TOP * unit, edge = std::max(1.0f, std::floor(unit));
  const DRAWN::Box box{air, top, wide - air * 2, foot - top - edge};
  if (count != nullptr) ::columns(image, box, look, *count);
  for (Whole one = look.from; one < look.from + look.count; ++one)
    DRAWN::handle(
      image, air + look.handles[one] * box.w, foot + unit,
      HISTOGRAM::SIDE * unit, ::TONES[one], CHART::ink(::INK));
}

}  // namespace

auto PHOTO::VIEWS::VALUES::HISTOGRAM::along(const CHART::Hand &hand) -> Float {
  return (hand.x - AIR) / std::max(hand.wide - AIR * 2, 1.0f);
}

auto PHOTO::VIEWS::VALUES::HISTOGRAM::grip(const CHART::Hand &hand, Float place)
  -> Float {
  const Float beside = along(hand) - place;
  const Flag on = std::abs(beside) * (hand.wide - AIR * 2) <= SIDE / 2 &&
                  hand.y >= hand.deep - ROW;
  return on ? beside : 0.0f;
}

void PHOTO::VIEWS::VALUES::HISTOGRAM::lay(
  GFX::Pass &pass, const GFX::Viewport &place, const Look &look, Whole stamp,
  const COUNTED::Answer &answer, const CHART::Paint &under) {
  CHART::lay(pass, place, ::NAME, stamp, [&](DRAWN::Image &image, Float unit) {
    ::painted(image, unit, look, answer.count.get());
    if (under) under(image, unit);
  });
}
