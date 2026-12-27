// SPDX-License-Identifier: AGPL-3.0-or-later
#include "growing.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIELDS = OWN::FIELDS;

constexpr KEYS::Row KEY = {
  .area = "Tools",
  .act = "Quick selection",
  .chord = {.code = Whole('W')},
  .shared = true};
constexpr STRING::Hot ACT = "act.growing";
constexpr Float FIRM = 50;

auto firm() -> SHEET::Field {
  SHEET::Field field = FIELDS::hardness();
  field.resting = ::FIRM;
  return field;
}

auto got() -> SHEET::Values {
  SHEET::Values values = OWN::values(GROWING::NAME);
  const TOOLS::SELECT::Join join = SELECTION::GET::join();
  values.front() = join == TOOLS::SELECT::INTERSECT ? 0.0f : Float(Whole(join));
  return values;
}

void set(const SHEET::Values &values) {
  SELECTION::choose(SELECTION::Join(Whole(values.front())));
  OWN::set(GROWING::NAME, values);
}

auto tip() -> ROSTER::Tip { return {}; }

const Flag filed =
  OWN::offer(GROWING::sheet()) &&
  ROSTER::offer(
    ROSTER::Tool{
      .name = GROWING::NAME,
      .key = ::KEY,
      .tip = ::tip,
      .slot = 3,
      .options = &GROWING::sheet(),
      .got = ::got,
      .set = ::set}) &&
  STROKE::offer(
    {.tool = GROWING::NAME,
     .act = ::ACT,
     .begin = [](const STROKE::Press &) { return STROKE::Engine{}; },
     .alt = true}) &&
  SELECTION::offer(
    {.tool = GROWING::NAME,
     .still = [](const PRESS::Pull &) {},
     .whole = true});

}  // namespace

auto PHOTO::VIEWS::GROWING::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    .name = NAME,
    .title = "tool.quick",
    .fields = {
      {.id = "join",
       .kind = SHEET::MARKS,
       .words = {"replace", "add", "subtract"}},
      FIELDS::size(),
      ::firm(),
      {.id = "all", .kind = SHEET::TICK}}};
  return sheet;
}
