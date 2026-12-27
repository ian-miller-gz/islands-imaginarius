// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "growing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GROWING::act;
using GROWING::next;
using PRESS::Pull;

auto wants(const Pull &) -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == GROWING::NAME;
}

void turned(const Pull &pull) {
  if (pull.opened) GROWING::begin(pull);
  if (GROWING::held().document == 0) return static_cast<void>(PRESS::drop());
  GROWING::reach(pull.to);
  GROWING::held().closed = pull.closed;
}

void dropped() {
  if (next().document != 0)
    next() = {};
  else
    static_cast<void>(GROWING::drop());
}

auto waits() -> Flag { return act().document != 0 && act().closed; }

const Flag filed = PRESS::offer(
                     {.name = "growing",
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = ::dropped}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = "growing",
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && GROWING::drop(); },
                       .stands = ::waits,
                       .ends = true});

}  // namespace
