// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.flat.hpp"

#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "composite.sheet.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole ROOM = 1024;

}  // namespace

void PHOTO::COMPOSITE::ready(Flat &flat, const Vector<Whole> &tiles) {
  const Whole fresh = Whole(std::ranges::count_if(tiles, [&flat](Whole tile) {
    return !flat.tiles.contains(tile);
  }));
  if (flat.tiles.size() + fresh > ::ROOM) flat.tiles.clear();
  for (const Whole tile : tiles)
    if (flat.tiles.size() < ::ROOM) flat.tiles.try_emplace(tile);
}

auto PHOTO::COMPOSITE::quick(Flat &flat, const Picture &picture, Whole tile)
  -> Tile {
  const auto found = flat.tiles.find(tile);
  const Aid aid{
    .memory = found == flat.tiles.end() ? nullptr : &found->second.effects};
  const auto [whole, mark] = program(picture, tile, {}, aid);
  const Cell corner = PICTURE::corner(picture.size, tile);
  if (found == flat.tiles.end() || whole.empty()) return laid(whole, corner);
  const Whole from = lowest(whole);
  if (mark <= from) return laid(whole, corner);
  auto &[sheets, under, effects] = found->second;
  Stack held(whole.begin() + Integer(from), whole.begin() + Integer(mark));
  if (sheets != held) {
    under.clear();
    run(under, held.data(), held.data() + held.size(), corner);
    sheets = std::move(held);
  }
  if (from + 1 == whole.size() && plain(whole[from])) return whole[from].tile;
  Buffers buffers = under;
  run(buffers, whole.data() + mark, whole.data() + whole.size(), corner);
  return stored(buffers.front());
}
