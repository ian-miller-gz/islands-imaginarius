// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.frame.hpp"
#include "../views.rim.hpp"
#include "../views.hearing.hpp"
#include "split.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SPLIT::LOWER;
using SPLIT::PAGES;
using SPLIT::UPPER;

constexpr Whole LAST = 900;
constexpr STRING::Hot LAYOUT = "region";

template <Whole REGION>
auto placed() -> GFX::Viewport {
  return ROOM::placed(SPLIT::box(REGION));
}

template <Whole REGION>
void lain(GFX::Pass &pass) {
  const SPLIT::View *view = SPLIT::view(SPLIT::GET::view(REGION));
  if (view != nullptr && view->lay != nullptr) view->lay(REGION, pass);
}

template <Whole REGION>
auto paged() -> Flag {
  return FACE::offer(
    FACE::Page{
      .name = PAGES[REGION],
      .layout = ::LAYOUT,
      .rank = FACE::REGION,
      .place = ::placed<REGION>,
      .under = ::lain<REGION>,
      .panel = ::LAYOUT});
}

void turned(Whole region) {
  const SPLIT::View *view = SPLIT::view(SPLIT::GET::view(region));
  if (view != nullptr && view->turn != nullptr) view->turn(region);
}

void turned() {
  SPLIT::pull();
  for (const Whole region : {UPPER, LOWER})
    if (SPLIT::shown(region)) SPLIT::press(region);
  SPLIT::ask();
  SPLIT::settle();
  for (const Whole region : {UPPER, LOWER}) ::turned(region);
}

void seated() {
  SPLIT::seat();
  for (const Whole region : {UPPER, LOWER})
    if (SPLIT::shown(region)) {
      SPLIT::dress(region);
      SPLIT::note(region);
    }
}

auto watched() -> STRING::Hot { return SPLIT::GET::view(SPLIT::GET::focus()); }

const Flag filed = [] {
  HEARING::focused(::watched);
  return ::paged<UPPER>() && ::paged<LOWER>() &&
         VIEWS::offer(
           Turn{.name = SPLIT::NAME, .stage = TURN, .turn = ::turned}) &&
         VIEWS::offer(
           Turn{
             .name = SPLIT::NAME,
             .stage = TURN,
             .rank = ::LAST,
             .turn = ::seated});
}();

}  // namespace

auto PHOTO::VIEWS::SPLIT::GET::page(Whole region) -> GUI::Handle {
  return region < REGIONS ? FACE::GET::page(PAGES[region]) : GUI::NONE;
}

auto PHOTO::VIEWS::SPLIT::GET::body(Whole region) -> GFX::Viewport {
  if (!shown(region)) return {};
  auto [x, y, w, h] = SPLIT::body(box(region), ROOM::GET::plan().headed);
  const Float deep = std::min({RIM::GET::deep(), w, h});
  return ROOM::placed({x + deep, y + deep, w - deep, h - deep});
}

auto PHOTO::VIEWS::SPLIT::GET::top() -> Float { return ROOM::GET::top(); }
