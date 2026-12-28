// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.limits.hpp"
#include "journal.taken.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using namespace PHOTO::PICTURE;

auto marked(Whole marks, Whole mark) -> Flag { return (marks & mark) != 0; }

}  // namespace

auto PHOTO::JOURNAL::PARTS::size(BYTES::Body &body) -> Size {
  const Whole w = BYTES::whole(body, 1, MOST);
  const Size size{w, BYTES::whole(body, 1, MOST)};
  if (!fits(size)) BYTES::refuse(body);
  return size;
}

auto PHOTO::JOURNAL::PARTS::name(BYTES::Body &body) -> String {
  const String name = BYTES::text(body, PALETTE::LETTERS * LIMIT::WIDE);
  if (std::ranges::count_if(name, BYTES::lead) > Wide(PALETTE::LETTERS))
    BYTES::refuse(body);
  return name;
}

auto PHOTO::JOURNAL::PARTS::table(Taking &taking) -> Tiles {
  Vector<Tiles> &tables = taking.known.tables;
  BYTES::Body &body = taking.body;
  const Whole from = BYTES::whole(body, 0, tables.size());
  Tiles tiles = from == 0 ? Tiles{size(body), nullptr} : tables[from - 1];
  const Whole most = PICTURE::tiles(tiles.size);
  Vector<Patch> patches;
  Whole place = 0;
  for (Whole left = BYTES::whole(body, 0, most); left > 0 && body.good;
       --left) {
    place += BYTES::whole(body, 0, most);
    if (place >= most) BYTES::refuse(body);
    patches.push_back({place++, tile(taking)});
  }
  if (!body.good) return {};
  if (!patches.empty()) tiles = with(tiles, patches);
  tables.push_back(tiles);
  return tiles;
}

auto PHOTO::JOURNAL::PARTS::piece(Taking &taking)
  -> std::shared_ptr<const Piece> {
  BYTES::Body &body = taking.body;
  if (BYTES::whole(body, 0, 1) == 0) return nullptr;
  Piece piece;
  piece.layer = BYTES::whole(body, 0, LIMIT::NUMBER);
  piece.x = Wide(BYTES::integer(body, LIMIT::FAR));
  piece.y = Wide(BYTES::integer(body, LIMIT::FAR));
  const Whole marks = BYTES::whole(body, 0, FLIPPED | COVER | CHOSEN | MOVED);
  piece.flipped = ::marked(marks, FLIPPED);
  piece.cover = ::marked(marks, COVER);
  piece.chosen = ::marked(marks, CHOSEN);
  piece.moved = ::marked(marks, MOVED);
  piece.quarters = BYTES::whole(body, 0, LIMIT::QUARTERS);
  piece.scale = BYTES::whole(body, 1, LIMIT::SCALE);
  piece.tiles = table(taking);
  piece.mask = cover(taking);
  piece.hole = {table(taking), cover(taking)};
  return std::make_shared<const Piece>(std::move(piece));
}
