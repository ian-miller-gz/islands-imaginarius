// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.snap.lines.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWPORT::Point;
using PHOTO::RULER::SNAP::Caught;
using PHOTO::RULER::SNAP::Lines;

constexpr Float HALF = 0.5f;

struct Met {
  Caught across, down;
};

auto caught(
  const SNAP::Asked &asked, SNAP::Ways ways, const Vector<Float> &across,
  const Vector<Float> &down) -> Met {
  const Float reach = SNAP::reach(asked.region),
              pace = SNAP::pace(asked.region);
  if (reach <= 0.0f) return {};
  const Lines lines = SNAP::lines(asked);
  Met met;
  if (ways != SNAP::DOWN)
    met.across = PHOTO::RULER::SNAP::caught(across, lines.across, reach, pace);
  if (ways != SNAP::ACROSS)
    met.down = PHOTO::RULER::SNAP::caught(down, lines.down, reach, pace);
  SNAP::mark(asked.region, met.across, met.down);
  return met;
}

auto by(Point place, const Met &met) -> Point {
  return {place.x + met.across.by, place.y + met.down.by};
}

auto edges(Integer from, Integer to, Float by) -> Vector<Float> {
  return {
    Float(from) + by, Float(from + to) * ::HALF + by, Float(to) + by};
}

}  // namespace

auto PHOTO::VIEWS::SNAP::moved(
  Whole region, const PICTURE::Window &box, Point by,
  const Vector<Whole> &besides, Ways ways) -> Point {
  const auto &[from, to] = box;
  return ::by(
    by, ::caught(
          {region, besides}, ways, ::edges(from.x, to.x, by.x),
          ::edges(from.y, to.y, by.y)));
}

auto PHOTO::VIEWS::SNAP::at(
  Whole region, Point place, const Vector<Whole> &besides, Ways ways)
  -> Point {
  return ::by(place, ::caught({region, besides}, ways, {place.x}, {place.y}));
}

auto PHOTO::VIEWS::SNAP::cell(Whole region, Point place, Point other)
  -> PICTURE::Cell {
  const Met met = ::caught({region, {}}, BOTH, {place.x}, {place.y});
  const auto [x, y] = PHOTO::RULER::SNAP::cell(::by(place, met), other);
  const VIEWPORT::Cell under = VIEWPORT::cell(place);
  return {met.across.any ? x : under.x, met.down.any ? y : under.y};
}

auto PHOTO::VIEWS::SNAP::guided(Whole region, Point place, Flag upright)
  -> Point {
  return ::by(
    place, ::caught(
             {region, {}, false}, upright ? ACROSS : DOWN, {place.x},
             {place.y}));
}
