// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "journal.taken.hpp"
#include "journal.tile.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using namespace PHOTO::PICTURE;

template <typename Value>
auto fetched(
  PARTS::Taking &taking, Whole number, Flag shade,
  std::shared_ptr<const Value> (*unpack)(BYTES::Body &))
  -> std::shared_ptr<const Value> {
  JOURNAL::Reading &reading = taking.reading;
  if (number == 0 || number > reading.tiles.size()) return nullptr;
  Stored &stored = reading.tiles[number - 1];
  if (stored.shade != shade) BYTES::refuse(taking.body);
  if (stored.shade != shade) return nullptr;
  if (const auto held = stored.tile.lock())
    return std::static_pointer_cast<const Value>(held);
  const Byte *bytes = reading.bytes.data();
  BYTES::Body body{bytes + stored.at, bytes + stored.end};
  auto made = unpack(body);
  stored.tile = made;
  return made;
}

auto based(PARTS::Taking &taking) -> Cover {
  BYTES::Body &body = taking.body;
  const Vector<Selection> &masks = taking.known.masks;
  const Whole from = BYTES::whole(body, 0, masks.size());
  if (from > 0 && !masks[from - 1]) BYTES::refuse(body);
  if (from > 0) return body.good ? *masks[from - 1] : Cover{};
  const Size size = PARTS::size(body);
  return {size, Channel(BYTES::whole(body, 0, PALETTE::WHOLE)), nullptr};
}

}  // namespace

auto PHOTO::JOURNAL::PARTS::tile(Taking &taking) -> Tile {
  const Whole number =
    BYTES::whole(taking.body, 0, taking.reading.tiles.size());
  return ::fetched<Pixels>(taking, number, false, JOURNAL::tile);
}

auto PHOTO::JOURNAL::PARTS::shade(Taking &taking) -> Shade {
  const Whole number =
    BYTES::whole(taking.body, 0, taking.reading.tiles.size() + 1);
  if (number <= 1) return number == 0 ? nullptr : PICTURE::whole();
  return ::fetched<Cells>(taking, number - 1, true, JOURNAL::shade);
}

auto PHOTO::JOURNAL::PARTS::cover(Taking &taking) -> Selection {
  Vector<Selection> &masks = taking.known.masks;
  BYTES::Body &body = taking.body;
  const Whole way = BYTES::whole(body, 0, WRITTEN + masks.size());
  if (way == NOTHING) return nullptr;
  if (way >= KNOWN) return masks[way - KNOWN];
  const Cover base = ::based(taking);
  const Whole most = tiles(base.size);
  Vector<Dab> dabs;
  Whole place = 0;
  for (Whole left = BYTES::whole(body, 0, most); left > 0 && body.good;
       --left) {
    place += BYTES::whole(body, 0, most);
    if (place >= most) BYTES::refuse(body);
    dabs.push_back({place++, shade(taking)});
  }
  if (!body.good) return nullptr;
  masks.push_back(std::make_shared<const Cover>(with(base, dabs)));
  return masks.back();
}
