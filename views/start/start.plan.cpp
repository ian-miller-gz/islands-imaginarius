// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "start.plan.hpp"

namespace {
using namespace PHOTO::VIEWS;

constexpr Float WIDE = 400.0f, LEAST = 200.0f, PAD = 16.0f;
constexpr Float BUTTON = 28.0f, GAP = 8.0f;
constexpr Float OVER = 14.0f, TITLE = 34.0f;
constexpr Float LINE = 16.0f;

}  // namespace

auto PHOTO::VIEWS::START::plan(const ROOM::Box &room, Whole files) -> Plan {
  Plan plan;
  const Float wide = std::min(::WIDE, room.w - 2 * ::GAP);
  plan.broad = wide == ::WIDE;
  const Float buttons = plan.broad ? ::BUTTON : 3 * ::BUTTON + 2 * ::GAP;
  const Float under = ::PAD + buttons;
  const Float bare = under + ::OVER + ::LINE + ::OVER;
  const Float left = room.h - 2 * ::GAP - bare;
  if (wide < ::LEAST || left < 0.0f) return plan;
  const Float fit = std::max(left - ::OVER - ::TITLE, 0.0f) / DEEP;
  plan.rows = std::min({files, ROWS, Whole(fit)});
  plan.line = under + ::OVER;
  plan.first = plan.line + ::TITLE;
  const Float end =
    plan.rows == 0 ? under : plan.first + Float(plan.rows) * DEEP;
  plan.drop = end + ::OVER;
  const Float deep = plan.drop + ::LINE + ::OVER;
  plan.sheet = {
    std::floor(room.x + (room.w - wide) / 2),
    std::floor(room.y + (room.h - deep) / 2), wide, deep};
  return plan;
}
