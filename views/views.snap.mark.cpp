// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "views.frame.hpp"
#include "views.regions.hpp"
#include "views.rulers.hpp"
#include "views.snap.lines.hpp"
#include "views.viewports.hpp"
#include "views.wire.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::RULER::SNAP::Caught;

constexpr STRING::Hot NAME = "snap";
constexpr Whole LATEST = 990;

struct Mark {
  Whole region = 0;
  Caught across, down;
  Flag fresh = false;
};
Mark mark;
Flag stands = false;

void turned() {
  const auto [region, across, down, fresh] = std::exchange(::mark, {});
  if (::stands) WIRE::hide(::NAME);
  ::stands = fresh && (across.any || down.any);
  if (!::stands) return;
  const auto [from, to] = VIEWPORTS::GET::window(region);
  Vector<WIRE::Piece> pieces;
  if (across.any)
    pieces.push_back(
      {{across.line, from.y}, {across.line, to.y}, 1.0f, WIRE::ACCENT});
  if (down.any)
    pieces.push_back(
      {{from.x, down.line}, {to.x, down.line}, 1.0f, WIRE::ACCENT});
  WIRE::show(REGIONS::GET::document(region), ::NAME, std::move(pieces));
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::LATEST, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::SNAP::mark(
  Whole region, const Caught &across, const Caught &down) {
  ::mark = {region, across, down, true};
}
