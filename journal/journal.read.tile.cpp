// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "journal.read.records.hpp"
#include "journal.tile.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;

constexpr Whole FRESH = PICTURE::TILES;

auto unpacked(Reading &reading, Whole at) -> std::shared_ptr<const void> {
  Vector<Ahead> &all = reading.ahead;
  while (reading.used < all.size() && all[reading.used].at < at) ++reading.used;
  if (reading.used == all.size() || all[reading.used].at != at) return {};
  return std::move(all[reading.used].made);
}

auto stored(Reading &reading, BYTES::Body &body, Flag shade) -> Flag {
  const Whole number = reading.tiles.size() + 1;
  static_cast<void>(BYTES::whole(body, number, number));
  const Whole at = Whole(body.at - reading.bytes.data());
  const Whole end = Whole(body.end - reading.bytes.data());
  std::shared_ptr<const void> made = ::unpacked(reading, at);
  if (made)
    body.at = body.end;
  else if (shade)
    made = JOURNAL::shade(body);
  else
    made = JOURNAL::tile(body);
  if (!BYTES::spent(body)) return false;
  reading.tiles.push_back({at, end, made, shade});
  if (reading.fresh.size() >= ::FRESH) reading.fresh.clear();
  reading.fresh.push_back(std::move(made));
  return true;
}

}  // namespace

auto PHOTO::JOURNAL::RECORD::packed(Reading &reading, BYTES::Body &body)
  -> Flag {
  return ::stored(reading, body, false);
}

auto PHOTO::JOURNAL::RECORD::shaded(Reading &reading, BYTES::Body &body)
  -> Flag {
  return ::stored(reading, body, true);
}
