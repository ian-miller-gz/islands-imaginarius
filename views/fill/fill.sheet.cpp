// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

enum Place { MODE, OPACITY, TOLERANCE, SMOOTH, NEAR, ALL };

auto number(Flag on) -> Float { return on ? 1.0f : 0.0f; }

}  // namespace

auto PHOTO::VIEWS::FILL::options() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    .name = NAME,
    .title = "tool.bucket",
    .fields = {
      {.id = "mode", .kind = SHEET::CHOICE, .words = ROWS::modes()},
      {.id = "opacity", .least = 1, .resting = 100, .role = SHEET::OPACITY},
      {.id = "tolerance", .most = 255, .resting = 32},
      {.id = "smooth", .kind = SHEET::TICK, .resting = 1},
      {.id = "near", .kind = SHEET::TICK, .resting = 1},
      {.id = "all", .kind = SHEET::TICK}}};
  return sheet;
}

auto PHOTO::VIEWS::FILL::GET::values() -> SHEET::Values {
  const auto &[where, way] = choice();
  return {
    Float(way.blend),        Float(way.opacity),
    Float(where.tolerance),  ::number(where.smooth),
    ::number(!where.every),  ::number(where.shown)};
}

void PHOTO::VIEWS::FILL::set(const SHEET::Values &values) {
  Choice now = GET::choice();
  now.way.blend = PICTURE::Blend(values[::MODE]);
  now.way.opacity = Whole(values[::OPACITY]);
  now.where.tolerance = Whole(values[::TOLERANCE]);
  now.where.smooth = values[::SMOOTH] > 0.0f;
  now.where.every = values[::NEAR] <= 0.0f;
  now.where.shown = values[::ALL] > 0.0f;
  choose(now);
}
