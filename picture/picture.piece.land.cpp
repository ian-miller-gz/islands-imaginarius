// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "picture.beyond.hpp"
#include "picture.piece.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto freed(const Picture &picture, const Tiles &tiles, Selection selection)
  -> Picture {
  Picture after = picture;
  const Whole found = place(picture, picture.piece->layer);
  if (found != NONE) after.layers[found].tiles = tiles;
  after.selection = std::move(selection);
  after.piece = nullptr;
  return after;
}

auto landed(PIECE::Work &work) -> Edit {
  const Picture &before = work.before;
  const Piece &piece = *before.piece;
  Selection selection;
  if (piece.chosen)
    selection = PICTURE::selection(shifted(
      with(Cover{work.wide.size}, work.dabs), work.all.from.x, work.all.from.y,
      before.size));
  Layer made = layer(work.wide, piece.layer);
  made.tiles = with(made.tiles, work.patches);
  made = BEYOND::narrow(std::move(made), work.all, before.size);
  Picture after = ::freed(before, made.tiles, std::move(selection));
  const Whole found = place(after, piece.layer);
  if (found != NONE) after.layers[found].beyond = made.beyond;
  return edit(PIECED, before, std::move(after));
}

void laid(PIECE::Work &work, Whole tile) {
  const Picture &wide = work.wide;
  const Piece &piece = *wide.piece;
  const Tile &under = at(layer(wide, piece.layer).tiles, tile);
  Tile made = PIECE::laid(under, piece, wide.size, tile);
  if (made != under) work.patches.push_back({tile, std::move(made)});
  if (piece.chosen)
    work.dabs.push_back({tile, PIECE::shade(piece, wide.size, tile)});
}

void widened(PIECE::Work &work) {
  const auto &[from, to] = work.all;
  Picture &wide = work.wide;
  if (from == Cell{} && to == window(wide.size).to) return;
  Piece piece = *wide.piece;
  const Layer held = layer(wide, piece.layer);
  piece.x -= 2 * from.x;
  piece.y -= 2 * from.y;
  wide.piece = std::make_shared<const Piece>(std::move(piece));
  wide.size = {Whole(to.x - from.x), Whole(to.y - from.y)};
  wide.layers = {BEYOND::wide(held, work.all)};
  wide.aimed = held.number;
}

}  // namespace

auto PHOTO::PICTURE::PIECE::begin(const Picture &picture) -> Work {
  Work work;
  work.before = work.wide = picture;
  work.edit = {PIECED, picture, picture};
  if (!picture.piece) return work;
  const auto [x, y] = corner(*picture.piece);
  const auto [w, h] = size(*picture.piece);
  work.all =
    BEYOND::room({{x, y}, {x + Integer(w), y + Integer(h)}}, picture.size);
  ::widened(work);
  work.reached = reached(*work.wide.piece, work.wide.size);
  return work;
}

auto PHOTO::PICTURE::PIECE::turn(Work &work, Whole tiles) -> Flag {
  if (!work.before.piece) return true;
  for (; tiles > 0 && work.next < work.reached.size(); --tiles, ++work.next)
    ::laid(work, work.reached[work.next]);
  if (work.next < work.reached.size()) return false;
  work.edit = ::landed(work);
  return true;
}

auto PHOTO::PICTURE::PIECE::done(Work &work) -> Edit {
  return std::move(work.edit);
}

auto PHOTO::PICTURE::PIECE::back(const Picture &picture) -> Edit {
  if (!picture.piece) return {PIECED, picture, picture};
  const Hole &hole = picture.piece->hole;
  return edit(PIECED, picture, ::freed(picture, hole.tiles, hole.selection));
}
