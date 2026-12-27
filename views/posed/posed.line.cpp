// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>

#include "../../disk.hpp"
#include "../../work.hpp"
#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
using Clock = std::chrono::steady_clock;

constexpr Float CALM = 0.1f;
constexpr Float SOON = 0.012f;
constexpr Float FIRST = 0.00001f;

Float rate = ::FIRST;

auto cost(const TOOLS::POSE::Lie &lie) -> Float {
  const PICTURE::Size size = state().before.size;
  return ::rate *
         Float(std::max<Whole>(PICTURE::met(size, lie.within).size(), 1));
}

void moved(PICTURE::Cell by) {
  const TOOLS::POSE::Held &held = *state().held;
  ANTS::show(
    state().document, ANTS::HAND, held.body.pictures.front().selection);
  ANTS::shift(
    state().document, ANTS::HAND, {held.from.x + by.x, held.from.y + by.y});
}

void laid(const TOOLS::POSE::Lie &lie) {
  const Clock::time_point since = Clock::now();
  const PICTURE::Picture made = TOOLS::POSE::laid(
    *state().held, lie, 0, &lie.within, WORK::CREW::share(0.0f));
  ANTS::show(state().document, ANTS::HAND, made.selection);
  ANTS::shift(state().document, ANTS::HAND, {});
  const std::chrono::duration<Float> spent = Clock::now() - since;
  ::rate *= std::clamp(spent.count() / ::cost(lie), 0.5f, 2.0f);
}

}  // namespace

void PHOTO::VIEWS::POSED::lined() {
  Standing &now = state();
  if (!now.held || now.lined == now.asked) return;
  const TOOLS::POSE::Lie lie = lying();
  const Flag rests = DISK::GET::clock() - now.changed > ::CALM;
  if (lie.by)
    ::moved(*lie.by);
  else if (rests || ::cost(lie) < ::SOON)
    ::laid(lie);
  else
    return ANTS::hide(now.document, ANTS::HAND);
  now.lined = now.asked;
}
