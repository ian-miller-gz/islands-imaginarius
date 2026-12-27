// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "values.curves.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
using CURVES::Knots;
using RECIPE::CHART::Box, RECIPE::CHART::Image;
namespace DRAWN = RECIPE::CHART;

constexpr STRING::Hot NAME = "curves", GHOST = "chart.ghost";
constexpr STRING::Hot GRID = "chart.grid", INK = "ink", PAPER = "paper";
constexpr STRING::Hot INKS[] = {
  "chart.tone", "chart.red", "chart.green", "chart.blue"};
constexpr Whole PARTS = 4, LIGHT = 3;
constexpr Float FULL = 255, THIN = 1, WIDE = 1.5f, KNOT = 7;

struct Look {
  std::array<Knots, 4> lines;
  Whole channel = 0, knot = NONE;
};

auto table(const Knots &knots) -> RECIPE::TABLE::Table {
  return RECIPE::TABLE::table(
    [line = RECIPE::CURVE::spline(knots)](Float value) {
      return RECIPE::CURVE::at(line, value * ::FULL) / ::FULL;
    });
}

void ground(
  Image &image, const Box &box, const Look &look, const RECIPE::Count *count) {
  const PICTURE::Colour grid = CHART::ink(::GRID);
  DRAWN::filled(
    image, {0, 0, Float(image.size.w), Float(image.size.h)},
    CHART::ink(::PAPER));
  if (count != nullptr) {
    PICTURE::Colour faint = CHART::ink(::INKS[look.channel]);
    faint.alpha = CHART::ink(::GHOST).alpha;
    const Whole of = look.channel == 0 ? ::LIGHT : look.channel - 1;
    DRAWN::columns(image, box, RECIPE::heights(count->channels[of]), faint);
  }
  DRAWN::grid(image, box, ::PARTS, grid);
  DRAWN::filled(image, {box.x, box.y, box.w, 1}, grid);
  DRAWN::filled(image, {box.x, box.y + box.h - 1, box.w, 1}, grid);
  DRAWN::filled(image, {box.x, box.y + 1, 1, box.h - 2}, grid);
  DRAWN::filled(image, {box.x + box.w - 1, box.y + 1, 1, box.h - 2}, grid);
}

void lines(Image &image, const Box &box, Float unit, const Look &look) {
  const Knots rest = {{0, 0}, {::FULL, ::FULL}};
  DRAWN::line(image, box, ::table(rest), ::THIN * unit, CHART::ink(::GRID));
  for (Whole one = 1; one < look.lines.size() && look.channel == 0; ++one)
    if (look.lines[one] != rest)
      DRAWN::line(
        image, box, ::table(look.lines[one]), ::THIN * unit,
        CHART::ink(::INKS[one]));
  const Knots &own = look.lines[look.channel];
  const PICTURE::Colour ink = CHART::ink(::INK);
  DRAWN::line(image, box, ::table(own), ::WIDE * unit, ink);
  for (Whole one = 0; one < own.size(); ++one)
    DRAWN::knot(
      image, box.x + own[one].in / ::FULL * box.w,
      box.y + (1 - own[one].out / ::FULL) * box.h, std::round(::KNOT * unit),
      one == look.knot, ink);
}

}  // namespace

void PHOTO::VIEWS::VALUES::CURVES::lay(
  GFX::Pass &pass, const GFX::Viewport &place, const Standing &standing) {
  const STRING::Hot page = VALUES::GET::laying();
  const Shown &now = CURVES::shown(page);
  const COUNTED::Answer answer = COUNTED::input(FACE::GET::page(page));
  Look look{.channel = now.channel, .knot = now.hold.knot};
  for (Whole one = 0; one < look.lines.size(); ++one)
    look.lines[one] = CURVES::line(standing.values, one);
  const Whole state = (look.knot + 1) * look.lines.size() + look.channel;
  CHART::lay(
    pass, place, ::NAME, CHART::stamp(answer.turn, state, standing.values),
    [&](Image &image, Float unit) {
      const Float air = std::round(AIR * unit);
      const Box box{
        air, air, Float(image.size.w) - air * 2, Float(image.size.h) - air * 2};
      ::ground(image, box, look, answer.count.get());
      ::lines(image, box, unit, look);
    });
}
