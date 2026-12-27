// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <memory>

#include "../cartridge.hpp"
#include "tools.pose.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::POSE;

auto sourced(const COMPOSITE::Levels &levels, Whole body) -> Sources {
  Sources made;
  const Picture &full = levels.pictures.front();
  for (Whole level = 0; level < levels.pictures.size(); ++level) {
    const Picture &one = levels.pictures[level];
    if (one.size != COMPOSITE::halved(full.size, level)) break;
    const Selection *mask = &one.selection;
    if (body != NONE) {
      if (body >= one.layers.size()) break;
      made.tiles.push_back(one.layers[body].tiles);
      mask = &one.layers[body].mask;
    }
    if (*mask) made.covers.push_back(**mask);
  }
  return made;
}

auto over(const Tile &made, const Tile &under) -> Tile {
  if (!made || !under) return made ? made : under;
  auto both = std::make_shared<Pixels>();
  for (Whole one = 0; one < both->size(); ++one)
    (*both)[one] = PICTURE::over((*made)[one], (*under)[one]);
  return both;
}

auto back(const Lay &lay) -> Cell {
  const Integer half = Integer(1) << lay.level;
  const auto near = [&](Integer by) { return -floored(by + half / 2, half); };
  const auto &[x, y] = lay.held.from;
  return {near(x + lay.lie.by->x), near(y + lay.lie.by->y)};
}

auto places(const Lay &lay, Size size, Whole tile) -> const RESAMPLE::Places & {
  thread_local RESAMPLE::Places places;
  lay.lie.way(corner(size, tile), lay.level, places);
  return places;
}

auto fits(const Lay &lay, Whole count) -> Flag {
  return lay.lie.by ? lay.level < count : count > 0;
}

}  // namespace

auto PHOTO::TOOLS::POSE::begin(const Held &held, const Lie &lie, Whole level)
  -> Lay {
  Lay lay{held, lie, level, {}};
  const Picture &rest = held.rest.pictures[level];
  const Flag whole = held.taking == LAYERS;
  for (Whole one = 0; one < held.layers.size(); ++one) {
    const Whole seat = place(rest, held.layers[one]);
    Sources &made = lay.sources[seat] = ::sourced(held.body, whole ? seat : 0);
    made.box = held.boxes[one];
    made.edged = whole && edged(rest.layers[seat]);
  }
  if (!whole) lay.sources[NONE] = ::sourced(held.body, NONE);
  return lay;
}

auto PHOTO::TOOLS::POSE::tile(const Lay &lay, Whole layer, Whole tile) -> Tile {
  const auto &[tiles, covers, box, edged] = lay.sources.at(layer);
  const Tile &under =
    at(lay.held.rest.pictures[lay.level].layers[layer].tiles, tile);
  const Size size = lay.held.rest.pictures[lay.level].size;
  if (!::fits(lay, tiles.size())) return under;
  const Tile made =
    lay.lie.by
      ? regathered(tiles[lay.level], ::back(lay), across(size), tile)
      : RESAMPLE::read(tiles, ::places(lay, size, tile), lay.lie.reading, box);
  return ::over(cut(made, size, tile), under);
}

auto PHOTO::TOOLS::POSE::shade(const Lay &lay, Whole layer, Whole tile)
  -> Shade {
  const auto &[tiles, covers, box, edged] = lay.sources.at(layer);
  const Size size = lay.held.rest.pictures[lay.level].size;
  if (!::fits(lay, covers.size())) return nullptr;
  if (lay.lie.by)
    return BEYOND::shade(
      covers[lay.level], ::back(lay), across(size), tile, edged);
  return RESAMPLE::shade(
    covers, ::places(lay, size, tile),
    lay.lie.reading == NEAREST ? NEAREST : BILINEAR);
}
