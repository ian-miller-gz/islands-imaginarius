// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole KEPT = 1024;

struct Reading {
  Whole document = 0, generation = 0;
  Flag own = true;
  TOOLS::CLONE::Sample sample = TOOLS::CLONE::CURRENT;
  PICTURE::Size size;
  PICTURE::SEARCH::Reader reader;
  Map<Whole, PICTURE::Tile> tiles;
};
Reading reading;

void follow(Whole onto) {
  const Whole document = SOURCE::GET::chosen().document;
  const Whole generation = SOURCE::GET::generation();
  const TOOLS::CLONE::Sample sample = HEAL::sample();
  const Flag own = document == onto;
  if (
    ::reading.document == document && ::reading.generation == generation &&
    ::reading.sample == sample && ::reading.own == own)
    return;
  PICTURE::Picture picture = SESSION::DOCUMENTS::GET::picture(document);
  if (!own) picture.face = PICTURE::BODY;
  const PICTURE::Size size = picture.size;
  ::reading = {document, generation,
               own,      sample,
               size,     TOOLS::CLONE::reader(std::move(picture), sample),
               {}};
}

}  // namespace

auto PHOTO::VIEWS::HEAL::read(
  Whole onto, const TOOLS::CLONE::Look &look, PICTURE::Cell by)
  -> TOOLS::CLONE::From {
  ::follow(onto);
  const TOOLS::CLONE::From from{
    [](Whole tile) { return ::reading.tiles[tile]; }, ::reading.size, by};
  Vector<Whole> due = TOOLS::CLONE::needed(from, look);
  if (::reading.tiles.size() + due.size() > ::KEPT) ::reading.tiles.clear();
  std::erase_if(due, [](Whole tile) { return ::reading.tiles.contains(tile); });
  Vector<PICTURE::Tile> made(due.size());
  static_cast<void>(WORK::CREW::share(0.0f)(due.size(), [&](Whole part) {
    made[part] = ::reading.reader(due[part]);
    return true;
  }));
  for (Whole each = 0; each < due.size(); ++each)
    ::reading.tiles[due[each]] = std::move(made[each]);
  return from;
}
