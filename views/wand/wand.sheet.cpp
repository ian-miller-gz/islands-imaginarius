// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

enum Place { JOIN, SAMPLE, TOLERANCE, SMOOTH, CONTIGUOUS, ALL };

constexpr Whole SIDES[] = {1, 3, 5, 11, 31};

auto sampled(Whole side) -> Whole {
  const auto past = std::ranges::upper_bound(::SIDES, std::max(side, SIDES[0]));
  return Whole(past - std::begin(::SIDES)) - 1;
}

}  // namespace

auto PHOTO::VIEWS::WAND::options() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    .name = NAME,
    .title = "tool.wand",
    .fields = {
      {.id = "join",
       .kind = SHEET::MARKS,
       .words = {"replace", "add", "subtract", "intersect"}},
      {.id = "sample",
       .kind = SHEET::CHOICE,
       .words = {"1", "3", "5", "11", "31"}},
      {.id = "tolerance", .most = TOOLS::FILL::MOST, .resting = 32},
      {.id = "smooth", .kind = SHEET::TICK, .resting = 1},
      {.id = "contiguous", .kind = SHEET::TICK, .resting = 1},
      {.id = "all", .kind = SHEET::TICK}}};
  return sheet;
}

auto PHOTO::VIEWS::WAND::GET::values() -> SHEET::Values {
  const Choice &now = choice();
  return {
    Float(SELECTION::GET::join()),
    Float(::sampled(now.sample)),
    Float(now.tolerance),
    Float(now.smooth),
    Float(!now.every),
    Float(now.shown)};
}

void PHOTO::VIEWS::WAND::set(const SHEET::Values &values) {
  Choice now = GET::choice();
  SELECTION::choose(SELECTION::Join(Whole(values[::JOIN])));
  now.sample = ::SIDES[Whole(values[::SAMPLE])];
  now.tolerance = Whole(values[::TOLERANCE]);
  now.smooth = values[::SMOOTH] > 0.0f;
  now.every = values[::CONTIGUOUS] <= 0.0f;
  now.shown = values[::ALL] > 0.0f;
  choose(now);
}
