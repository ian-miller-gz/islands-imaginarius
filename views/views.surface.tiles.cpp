// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <unordered_set>
#include <utility>

#include "../work.hpp"
#include "views.surface.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Held;
using SURFACE::Screen;

constexpr Float FIRST = 0.00003f, SHARE = 0.25f, MOST = 0.002f;
constexpr Whole ROOM = 1024;
Float mean = FIRST;

auto ready(const Screen &screen, Whole tile) -> Flag {
  const auto found = screen.held.find(tile);
  return found != screen.held.end() &&
         found->second.version >= screen.tiles[tile].changed;
}

void learnt(Whole tiles, double seconds) {
  if (tiles < 4) return;
  const Float one = std::min(Float(seconds) / Float(tiles), ::MOST);
  ::mean += (one - ::mean) * ::SHARE;
}

void thinned(Screen &screen, const Vector<Whole> &tiles) {
  const std::unordered_set<Whole> wanted(tiles.begin(), tiles.end());
  std::erase_if(
    screen.held, [&](const auto &one) { return !wanted.contains(one.first); });
}

void readied(Screen &screen, const Vector<Whole> &tiles) {
  if (*SURFACE::GET::trial(screen.document) != '\0')
    COMPOSITE::ready(screen.flat, tiles);
  else
    screen.flat.tiles.clear();
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::cost() -> Float { return ::mean; }

void PHOTO::VIEWS::SURFACE::compare(
  Screen &screen, const PICTURE::Picture &picture) {
  const COMPOSITE::Change change = COMPOSITE::changed(screen.laid, picture);
  screen.laid = picture;
  if (change.tiles.empty()) return;
  ++screen.version;
  screen.changed = moment();
  for (const Whole tile : change.tiles)
    screen.tiles[tile].changed = screen.version;
}

auto PHOTO::VIEWS::SURFACE::late(
  const Screen &screen, const Vector<Whole> &tiles) -> Vector<Whole> {
  Vector<Whole> late;
  std::ranges::copy_if(tiles, std::back_inserter(late), [&](Whole tile) {
    return screen.tiles[tile].written < screen.tiles[tile].changed;
  });
  return late;
}

auto PHOTO::VIEWS::SURFACE::written(
  const Screen &screen, const Vector<Whole> &tiles) -> Flag {
  return std::ranges::all_of(
    tiles, [&](Whole tile) { return screen.tiles[tile].written != 0; });
}

auto PHOTO::VIEWS::SURFACE::make(
  Screen &screen, const Vector<Whole> &tiles, Float seconds) -> Flag {
  Vector<Whole> owed;
  std::ranges::copy_if(tiles, std::back_inserter(owed), [&](Whole tile) {
    return !::ready(screen, tile);
  });
  if (screen.held.size() > ::ROOM) ::thinned(screen, tiles);
  Vector<Held> made(owed.size());
  ::readied(screen, owed);
  const double since = moment();
  const Whole count = WORK::CREW::run(
    owed.size(),
    [&](Whole at) {
      made[at] = {
        screen.version, COMPOSITE::quick(screen.flat, screen.laid, owed[at])};
    },
    seconds);
  ::learnt(count, moment() - since);
  for (Whole at = 0; at < count; ++at)
    screen.held.insert_or_assign(owed[at], std::move(made[at]));
  SURFACE::count(count, 0);
  return count == owed.size();
}
