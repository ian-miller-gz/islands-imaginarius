// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.hpp"

#include "split.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SPLIT::Standing;

Standing standing, before;
SPLIT::Taker told;

auto headed() -> Flag { return ROOM::GET::plan().headed; }

}  // namespace

auto PHOTO::VIEWS::SPLIT::state() -> const Standing & { return ::standing; }

auto PHOTO::VIEWS::SPLIT::taker() -> const Taker & { return ::told; }

void PHOTO::VIEWS::SPLIT::hold(const Taker &taker) { ::told = taker; }

void PHOTO::VIEWS::SPLIT::begin(const Standing &wanted) { ::standing = wanted; }

void PHOTO::VIEWS::SPLIT::stand(const Standing &wanted) {
  ::standing = wanted;
  settle();
}

auto PHOTO::VIEWS::SPLIT::whole() -> ROOM::Box {
  return ROOM::GET::plan().regions;
}

auto PHOTO::VIEWS::SPLIT::shown(Whole region) -> Flag {
  if (region >= REGIONS) return false;
  if (::standing.alone != NONE) return region == ::standing.alone;
  const Flag both = ::standing.open && roomy(whole());
  if (!::headed()) return region == (both ? ::standing.focus : UPPER);
  return region == UPPER || both;
}

auto PHOTO::VIEWS::SPLIT::parts() -> Parts {
  const ROOM::Box room = whole();
  const Float deep = GET::opened() ? held(room, ::standing.share) : 0.0f;
  return parted(room, deep, ::headed());
}

auto PHOTO::VIEWS::SPLIT::box(Whole region) -> ROOM::Box {
  if (!shown(region)) return {};
  const Parts now = parts();
  return GET::opened() && region == LOWER ? now.lower : now.upper;
}

void PHOTO::VIEWS::SPLIT::open(Flag on) {
  if (on && (GET::opened() || !roomy(whole()))) return;
  stand({.open = on, .share = ::standing.share, .focus = on ? LOWER : UPPER});
}

void PHOTO::VIEWS::SPLIT::share(Float share) {
  const ROOM::Box room = whole();
  const Float deep = asked(room, share);
  if (deep <= 0.0f) return open(false);
  const Whole focus = GET::opened() ? ::standing.focus : LOWER;
  stand({.open = true, .share = deep / room.h, .focus = focus});
}

void PHOTO::VIEWS::SPLIT::widen() {
  if (::standing.alone != NONE) return stand(::before);
  if (!GET::opened()) return;
  ::before = ::standing;
  Standing wanted = ::standing;
  wanted.alone = wanted.focus;
  stand(wanted);
}

void PHOTO::VIEWS::SPLIT::focus(Whole region) {
  if (!shown(region)) return;
  Standing wanted = ::standing;
  wanted.focus = region;
  stand(wanted);
}

auto PHOTO::VIEWS::SPLIT::GET::opened() -> Flag {
  return shown(UPPER) && shown(LOWER);
}

auto PHOTO::VIEWS::SPLIT::GET::share() -> Float { return ::standing.share; }

auto PHOTO::VIEWS::SPLIT::GET::focus() -> Whole {
  if (shown(::standing.focus)) return ::standing.focus;
  return ::standing.focus == UPPER ? LOWER : UPPER;
}
