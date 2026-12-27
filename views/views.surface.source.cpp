// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.surface.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Look;
using SURFACE::Screen;

constexpr double CALM = 0.12;
constexpr Float MORE = 0.004f;

struct Seat {
  Screen *screen;
  Vector<Whole> late;
};

auto seated(const Look &look, const PICTURE::Picture &picture) -> Seat {
  Screen &screen =
    SURFACE::screen(look.document, picture.level, NONE, picture.size);
  SURFACE::compare(screen, picture);
  return {
    &screen,
    SURFACE::late(screen, SURFACE::viewed(look, picture.size, picture.level))};
}

auto dear(const Vector<Whole> &late, Float more) -> Flag {
  return Float(late.size()) * SURFACE::cost() > SURFACE::left() + more;
}

auto coarser(const Look &look, const SURFACE::Follow &now, Whole level)
  -> const Screen * {
  Seat seat{};
  while (++level <= now.whole) {
    seat = ::seated(look, now.levels.pictures[level]);
    if (!::dear(seat.late, 0.0f)) break;
  }
  SURFACE::finish(*seat.screen, seat.late, 0.0f);
  return seat.screen;
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::sourced(Whole region, const Look &look)
  -> const Screen * {
  if (const PICTURE::Picture *trial = apart(look.document, region))
    return tried(region, look, *trial);
  const Whole wanted = level(look.scale);
  const Follow &now = follow(look.document, wanted);
  const auto &[levels, whole, behind] = now;
  if (whole < wanted) {
    note(region, look.document, 1);
    return old(region, look, wanted);
  }
  const auto [first, owed] = ::seated(look, levels.pictures[wanted]);
  const Flag hurried =
    first->rough && moment() - first->changed < ::CALM && !owed.empty();
  if (wanted == whole || !(hurried || ::dear(owed, ::MORE))) {
    finish(*first, owed, 0.0f);
    first->rough = false;
    note(region, look.document, 0);
    if (owed.empty()) ahead(look, now);
    return first;
  }
  const Screen *coarse = ::coarser(look, now, wanted);
  first->rough = hurried || !finish(*first, owed, left());
  note(region, look.document, first->rough ? owed.size() : 0);
  return first->rough ? coarse : first;
}
