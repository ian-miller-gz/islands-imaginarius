// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <optional>

#include "../../disk.hpp"
#include "../../work.hpp"
#include "../views.surface.screen.hpp"
#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
using SURFACE::Sight;
using Clock = std::chrono::steady_clock;

constexpr Float CALM = 0.1f;
constexpr Float SOON = 0.008f;
constexpr Float WHOLE = 0.024f;
constexpr Float LONG = 0.03f;
constexpr Float FIRST = 0.00002f;

Float rate = ::FIRST;

auto cost(const PICTURE::Window &view) -> Float {
  const Whole layers = std::max<Whole>(state().held->layers.size(), 1);
  return rate * Float(layers * POSED::tiles(view));
}

auto level(const Sight &sight, Flag rests) -> Whole {
  Whole level = sight.level;
  const auto dear = [&] {
    const PICTURE::Window view = POSED::seen(sight, level);
    const Float laid = ::cost(view);
    return laid > ::SOON ||
           laid + SURFACE::cost() * Float(POSED::tiles(view)) > ::WHOLE;
  };
  while (!rests && level < COMPOSITE::HALVES && dear()) ++level;
  return level;
}

void laid(Whole region, const POSED::View &view) {
  POSED::Standing &now = state();
  const Clock::time_point since = Clock::now();
  const PICTURE::Picture made = TOOLS::POSE::laid(
    *now.held, POSED::lying(), view.level, &view.window,
    WORK::CREW::share(0.0f));
  const std::chrono::duration<Float> spent = Clock::now() - since;
  rate *= std::clamp(spent.count() / ::cost(view.window), 0.5f, 2.0f);
  now.views[region] = view;
  static_cast<void>(SURFACE::show(now.document, POSED::NAME, region, made));
}

auto wanted(Whole region, Flag rests) -> std::optional<POSED::View> {
  const POSED::Standing &now = state();
  const Sight sight = SURFACE::GET::sight(region);
  if (sight.document != now.document) return std::nullopt;
  const POSED::View &view = now.views[region];
  const Flag fresh = view.asked == now.asked && view.level >= sight.level &&
                     POSED::holds(view.window, POSED::seen(sight, view.level));
  if (fresh && (view.level == sight.level || !rests)) return std::nullopt;
  const Whole level = ::level(sight, rests);
  return POSED::View{now.asked, level, POSED::seen(sight, level)};
}

void halved(COMPOSITE::Levels &body) {
  const PICTURE::Picture full = body.pictures.front();
  COMPOSITE::follow(body, full, COMPOSITE::HALVES, WORK::CREW::share(0.0f));
}

}  // namespace

void PHOTO::VIEWS::POSED::lay() {
  Standing &now = state();
  const Flag outline =
    now.taking == POSE::OUTLINE && now.before.face != PICTURE::QUICK;
  if (busy() || !now.held || now.landed || outline) return;
  const Flag rests = DISK::GET::clock() - now.changed > ::CALM;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const std::optional<View> view = ::wanted(region, rests);
    if (!view) continue;
    POSE::ready(*now.held, view->level, WORK::CREW::share(0.0f));
    if (now.bent) ::halved(now.held->body);
    if (rests && ::cost(view->window) > ::LONG) return make(region, *view);
    ::laid(region, *view);
  }
}
