// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;

auto piece() -> PICTURE::Piece {
  const PICTURE::Picture &before = state().before;
  if (state().taking == TOOLS::POSE::LOOSE) return *before.piece;
  return {
    .mask = before.selection,
    .x = Integer(before.size.w),
    .y = Integer(before.size.h)};
}

}  // namespace

void PHOTO::VIEWS::POSED::outline() {
  Standing &now = state();
  if (now.landed && std::exchange(now.lined, 0) != 0)
    ANTS::hide(now.document, ANTS::HAND);
  if (now.taking == POSE::LAYERS || now.landed) return;
  SELECTION::cover(now.document);
  PICTURE::Piece piece = ::piece();
  piece.x += 2 * now.by.x;
  piece.y += 2 * now.by.y;
  const Flag quick = now.before.face == PICTURE::QUICK;
  if (now.bent || now.kept || quick) piece.mask = nullptr;
  PIECE::hold(now.document, piece);
  if (now.taking == POSE::OUTLINE && !quick && !piece.mask) lined();
}
