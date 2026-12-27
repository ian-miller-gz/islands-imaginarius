// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../views.align.hpp"
#include "move.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole FIRST = 3, EDGES = 6;

auto button(STRING::Hot id, STRING::Hot mark) -> SHEET::Field {
  return {.id = id, .kind = SHEET::ACT, .words = {mark}};
}

}  // namespace

auto PHOTO::VIEWS::MOVE::options() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    .name = NAME,
    .title = "tool.move",
    .fields = {
      {.id = "auto", .kind = SHEET::TICK},
      {.id = "whom", .kind = SHEET::CHOICE, .words = {"layer", "group"}},
      {.id = "box", .kind = SHEET::TICK},
      ::button("left", "align.left"),
      ::button("centre", "align.centre"),
      ::button("right", "align.right"),
      ::button("top", "align.top"),
      ::button("middle", "align.middle"),
      ::button("bottom", "align.bottom"),
      ::button("across", "spread.across"),
      ::button("down", "spread.down")}};
  return sheet;
}

void PHOTO::VIEWS::MOVE::press(Whole field) {
  const Whole document = SESSION::DOCUMENTS::GET::front();
  if (document == 0 || field < ::FIRST) return;
  const Whole at = field - ::FIRST;
  if (at < ::EDGES)
    LAYERS::align(document, PHOTO::ALIGN::Edge(at));
  else
    LAYERS::distribute(document, PHOTO::ALIGN::Axis(at - ::EDGES));
}

auto PHOTO::VIEWS::MOVE::values() -> SHEET::Values {
  const auto &[automatic, whom, boxed] = choice();
  return {automatic ? 1.0f : 0.0f, Float(whom), boxed ? 1.0f : 0.0f};
}

void PHOTO::VIEWS::MOVE::set(const SHEET::Values &values) {
  choice() = {values[0] > 0.0f, Whom(values[1]), values[2] > 0.0f};
}
