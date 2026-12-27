// SPDX-License-Identifier: AGPL-3.0-or-later
#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PEN::act;
using ROSTER::Tool;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SLOT = 13, DRAWN = 107;

auto pen() -> Tool {
  return {
    .name = PEN::PEN,
    .key = {.area = "Tools", .act = "Pen", .chord = {.code = Whole('P')}},
    .slot = ::SLOT,
    .rank = 0,
    .options = &PEN::sheet(),
    .got = PEN::got,
    .set = PEN::set,
    .act = [](Whole field) { PEN::acted(PEN::sheet().fields[field].id); }};
}

auto direct() -> Tool {
  return {
    .name = PEN::DIRECT,
    .key =
      {.area = "Tools",
       .act = "Direct selection",
       .chord = {.code = Whole('A')}},
    .slot = ::SLOT,
    .rank = 1,
    .options = &PEN::acts(),
    .got = [] { return SHEET::Values{}; },
    .set = [](const SHEET::Values &) {},
    .act = [](Whole field) { PEN::acted(PEN::acts().fields[field].id); }};
}

void changed(STRING::Hot, STRING::Hot) {
  static_cast<void>(PEN::end());
  PEN::drop();
  act() = {};
}

void closed(Whole document) {
  if (document == act().document) act() = {};
}

auto stands() -> Flag { return PEN::waits() || act().due || act().shown; }

const Flag filed =
  ROSTER::offer(::pen()) && ROSTER::offer(::direct()) &&
  ROSTER::offer(ROSTER::Hearer{PEN::NAME, ::changed}) &&
  DOCUMENTS::offer({.name = PEN::NAME, .closed = ::closed}) &&
  VIEWS::offer(
    Turn{.name = PEN::NAME, .stage = TURN, .rank = ::DRAWN, .turn = PEN::turn}) &&
  STEPS::offer(
    STEPS::Step{
      .name = PEN::NAME,
      .rank = STEPS::ACT,
      .escape = PEN::end,
      .enter = PEN::end,
      .stands = ::stands,
      .undo = [] { return PEN::waits() && PEN::remove(); }});

}  // namespace

auto PHOTO::VIEWS::PEN::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::PEN::hand() -> STRING::Hot {
  const std::string_view name = ROSTER::GET::hand().name;
  return name == PEN ? PEN : name == DIRECT ? DIRECT : "";
}

auto PHOTO::VIEWS::PEN::within(Whole region) -> double {
  constexpr double REACH = 7;
  return REACH * HANDLES::unit(region);
}

auto PHOTO::VIEWS::PEN::placed(VIEWPORT::Point at) -> PATH::Point {
  return {double(at.x), double(at.y)};
}
