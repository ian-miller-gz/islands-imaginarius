// SPDX-License-Identifier: AGPL-3.0-or-later
#include "polygon.hpp"

#include <string_view>
#include <utility>

#include "../../work.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POLYGON::act;

const Flag filed =
  ROSTER::offer(
    ROSTER::Tool{
      .name = POLYGON::NAME,
      .key =
        {.area = "Tools",
         .act = "Polygonal lasso",
         .chord = {.code = Whole('L')},
         .shared = true},
      .tip = [] { return ROSTER::Tip{.size = 1}; },
      .slot = 2,
      .rank = 1,
      .options = &POLYGON::sheet(),
      .got = POLYGON::got,
      .set = POLYGON::set}) &&
  ROSTER::offer(
    ROSTER::Hearer{
      .name = POLYGON::NAME,
      .turned = [](STRING::Hot, STRING::Hot) {
        static_cast<void>(POLYGON::drop());
      }}) &&
  SELECTION::offer({.tool = POLYGON::NAME, .still = POLYGON::press});

}  // namespace

auto PHOTO::VIEWS::POLYGON::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::POLYGON::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.document == 0) return false;
  ANTS::hide(last.document, ANTS::HAND);
  SELECTION::cover(0);
  if (last.work) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}

void PHOTO::VIEWS::POLYGON::close() {
  if (act().corners.size() < LEAST)
    static_cast<void>(drop());
  else
    act().closed = true;
}

auto PHOTO::VIEWS::POLYGON::back() -> Flag {
  Act &now = act();
  if (now.document == 0 || now.closed) return false;
  if (now.corners.size() == 1) return drop();
  now.spare.push_back(now.corners.back());
  now.corners.pop_back();
  now.last = 0.0f;
  return true;
}

auto PHOTO::VIEWS::POLYGON::again() -> Flag {
  Act &now = act();
  if (now.spare.empty() || now.closed) return false;
  now.corners.push_back(now.spare.back());
  now.spare.pop_back();
  return true;
}
