// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.surface.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Look;

constexpr Integer AROUND = 3 * PICTURE::SIDE;
constexpr Float LEAST = 0.002f;
constexpr Whole FEW = 32, MOST = 400;

auto made(
  const Look &look, const PICTURE::Picture &picture, const Vector<Whole> &tiles)
  -> Flag {
  SURFACE::Screen &screen =
    SURFACE::screen(look.document, picture.level, NONE, picture.size);
  SURFACE::compare(screen, picture);
  Vector<Whole> late = SURFACE::late(screen, tiles);
  if (late.empty()) return false;
  if (late.size() > ::FEW) late.resize(::FEW);
  if (SURFACE::make(screen, late, SURFACE::left()))
    SURFACE::carry(screen, late);
  return true;
}

auto all(PICTURE::Size size) -> Vector<Whole> {
  return PICTURE::met(size, PICTURE::window(size));
}

}  // namespace

void PHOTO::VIEWS::SURFACE::ahead(const Look &look, const Follow &follow) {
  const auto &[levels, whole, late] = follow;
  if (left() < ::LEAST || *GET::trial(look.document) != '\0') return;
  const Whole wanted = level(look.scale);
  if (wanted > whole) return;
  const PICTURE::Picture &near = levels.pictures[wanted];
  if (::made(look, near, viewed(look, near.size, wanted, ::AROUND))) return;
  for (Whole at = wanted + 1; at <= whole; ++at)
    if (const PICTURE::Picture &far = levels.pictures[at];
        PICTURE::tiles(far.size) <= ::MOST) {
      if (::made(look, far, ::all(far.size))) return;
      break;
    }
  if (wanted == 0) return;
  const PICTURE::Picture &fine = levels.pictures[wanted - 1];
  ::made(look, fine, viewed(look, fine.size, wanted - 1));
}
