// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "rulers.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::RULER::Tick;
using WIRE::Piece;

constexpr STRING::Hot PAGE = "photo";
constexpr Float HALF = 0.5f, MORE = 4.0f;
constexpr Float DEPTHS[] = {4.0f, 7.0f, PHOTO::RULER::DEEP};

}  // namespace

auto PHOTO::VIEWS::RULERS::placed(const Ruler &ruler, Float along, Float across) -> VIEWPORT::Point {
  const Float x = ruler.along + along, y = ruler.across + across;
  return ruler.upright ? VIEWPORT::Point{y, x} : VIEWPORT::Point{x, y};
}

auto PHOTO::VIEWS::RULERS::mark(const Ruler &ruler, Float at, Float deep, WIRE::Ink ink) -> Piece {
  return {
    placed(ruler, at, ruler.deep - deep), placed(ruler, at, ruler.deep),
    std::max(std::round(ruler.unit), 1.0f), ink};
}

auto PHOTO::VIEWS::RULERS::inks() -> WIRE::Colours {
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const auto ink = [page](STRING::Hot style) {
    return GUI::GET::style(page, style).color;
  };
  return {ink("muted"), ink("ruler"), ink("accent"), ink("hairline")};
}

auto PHOTO::VIEWS::RULERS::pieces(const Ruler &ruler, const Vector<Tick> &ticks) -> Vector<Piece> {
  const Float half = ruler.deep * ::HALF;
  Vector<Piece> made = {
    {placed(ruler, -ruler.deep, half), placed(ruler, ruler.length, half),
     ruler.deep + ::MORE, WIRE::LIGHT}};
  for (const Tick &tick : ticks)
    if (tick.at >= 0.0f)
      made.push_back(mark(
        ruler, tick.at, ::DEPTHS[tick.deep] * ruler.unit, WIRE::DARK));
  const Float rim = ruler.deep - ::HALF;
  made.push_back(
    {placed(ruler, 0.0f, rim), placed(ruler, ruler.length, rim), 1.0f,
     WIRE::WASH});
  return made;
}
