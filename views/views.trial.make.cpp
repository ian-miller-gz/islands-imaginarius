// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "views.frame.hpp"
#include "views.surface.hpp"
#include "views.trial.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRIAL::state;

constexpr Whole LAID = 130;

void turned() {
  const TRIAL::Standing &now = state();
  if (!now.want || now.landing || TRIAL::busy()) return;
  const Whole focus = SPLIT::GET::focus();
  for (Whole at = 0; at < SPLIT::REGIONS; ++at)
    if (
      std::optional<TRIAL::Bake> bake =
        TRIAL::wanted((focus + at) % SPLIT::REGIONS)) {
      TRIAL::begin(std::move(*bake));
      if (TRIAL::busy()) return;
    }
}

const Flag filed = VIEWS::offer(
  Turn{.name = TRIAL::NAME, .stage = TURN, .rank = ::LAID, .turn = ::turned});

auto beside(
  const PICTURE::Picture &shown, const PICTURE::Picture &before,
  const PICTURE::Picture &made, const PICTURE::Window &part)
  -> PICTURE::Picture {
  Vector<PICTURE::Patch> patches;
  for (const Whole tile : PICTURE::met(made.size, part))
    if (const PICTURE::Tile laid = PICTURE::target(made, tile);
        laid != PICTURE::target(before, tile))
      patches.push_back({tile, laid});
  return PICTURE::put(shown, patches);
}

}  // namespace

void PHOTO::VIEWS::TRIAL::laid(const Bake &bake) {
  Standing &now = state();
  if (!now.want || bake.part.document != now.document) return;
  View &view = now.views[bake.region];
  PICTURE::Picture made = BAKE::done(*bake.work);
  if (bake.joined) {
    const COMPOSITE::Levels *levels =
      SURFACE::followed(now.document, bake.part.level);
    if (levels == nullptr) return void(view = {});
    made = ::beside(
      view.picture, levels->pictures[bake.part.level], made, bake.part.window);
  }
  view = {bake.asked, bake.view, std::move(made)};
  static_cast<void>(
    SURFACE::show(now.document, NAME, bake.region, view.picture));
}

void PHOTO::VIEWS::TRIAL::show(PICTURE::Picture picture) {
  if (!GET::standing() || GET::landing()) return;
  Standing &now = state();
  now.want.reset();
  now.views = {};
  halt();
  now.shown = std::move(picture);
  static_cast<void>(SURFACE::show(now.document, NAME, now.shown));
}

void PHOTO::VIEWS::TRIAL::show(Whole region, PICTURE::Picture picture) {
  Standing &now = state();
  if (!GET::standing() || now.landing) return;
  now.want.reset();
  now.asked = std::max<Whole>(now.asked, 1);
  View &view = now.views[region];
  view = {now.asked, SURFACE::GET::sight(region), std::move(picture)};
  static_cast<void>(SURFACE::show(now.document, NAME, region, view.picture));
}

void PHOTO::VIEWS::TRIAL::show(const BAKE::Want &want) {
  if (!GET::standing() || GET::landing()) return;
  state().want = want;
  ++state().asked;
}

void PHOTO::VIEWS::TRIAL::rest() {
  if (GET::standing()) show(PICTURE::Picture(GET::before()));
}
