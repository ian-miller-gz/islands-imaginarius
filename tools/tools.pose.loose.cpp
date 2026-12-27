// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto piece(const TOOLS::POSE::Held &held) -> Piece {
  if (held.before.piece) return *held.before.piece;
  const Picture &body = held.body.pictures.front();
  Piece made{.tiles = body.layers.front().tiles, .mask = body.selection};
  made.layer = held.layers.front();
  made.x = held.from.x * 2 + Integer(body.size.w);
  made.y = held.from.y * 2 + Integer(body.size.h);
  made.hole = {layer(held.before, made.layer).tiles, held.before.selection};
  return made;
}

}  // namespace

auto PHOTO::TOOLS::POSE::loose(const Held &held, Cell by, const String &act)
  -> Edit {
  if (held.taking != CHOSEN && held.taking != LOOSE)
    return {PIECED, held.before, held.before, {}, act};
  const Flag taken = held.taking == CHOSEN || held.copy;
  Picture after = taken ? held.rest.pictures.front() : held.before;
  Piece piece = ::piece(held);
  if (held.taking == LOOSE && held.copy)
    piece.hole = {layer(after, piece.layer).tiles, nullptr};
  piece.x += by.x * 2;
  piece.y += by.y * 2;
  piece.moved = true;
  after.selection = nullptr;
  after.piece = std::make_shared<const Piece>(std::move(piece));
  return edit(PIECED, held.before, std::move(after), act);
}
