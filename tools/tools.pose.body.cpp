// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::POSE::Held;

void parted(const Vector<Whole> &moving, Picture &rest, Picture &body) {
  for (Whole one = 0; one < rest.layers.size(); ++one) {
    Layer &layer = rest.layers[one];
    const Flag moves = std::ranges::find(moving, layer.number) != moving.end();
    if (moves)
      layer.tiles.table = nullptr;
    else if (one < body.layers.size())
      body.layers[one].tiles.table = nullptr;
    if (!moves || !layer.beyond) continue;
    Beyond bare = *layer.beyond;
    bare.tiles.table = nullptr;
    layer.beyond = std::make_shared<const Beyond>(std::move(bare));
  }
}

void widened(Held &held, const WORK::Share &share) {
  const Picture &full = held.rest.pictures.front();
  Window all = window(full.size);
  for (const Whole number : held.layers)
    all = BEYOND::joined(all, TOOLS::POSE::reach(layer(full, number)));
  all = BEYOND::room(all, full.size);
  if (all.from == Cell{} && all.to == window(full.size).to) return;
  Picture body = full;
  body.size = {Whole(all.to.x - all.from.x), Whole(all.to.y - all.from.y)};
  body.selection = nullptr;
  for (Layer &layer : body.layers)
    if (std::ranges::find(held.layers, layer.number) != held.layers.end())
      layer = BEYOND::wide(layer, all, TOOLS::POSE::edged(layer));
    else
      layer = {.number = layer.number, .tiles = {body.size, nullptr}};
  TOOLS::POSE::Lie lie;
  lie.lie = RESAMPLE::shift({-double(all.from.x), -double(all.from.y)});
  TOOLS::POSE::redrawn(body, held.layers, lie, share);
  held.body = {};
  held.body.pictures.front() = std::move(body);
  held.from = all.from;
}

}  // namespace

void PHOTO::TOOLS::POSE::layered(
  Held &held, const COMPOSITE::Levels &levels, const WORK::Share &share) {
  if (!held.copy) held.rest = levels;
  Picture &full = held.rest.pictures.front();
  full = held.copy ? twinned(held.before) : held.before;
  held.layers = spanned(full);
  Vector<Whole> moving = held.layers;
  std::erase_if(
    moving, [&](Whole number) { return !bodied(full, layer(full, number)); });
  held.body = held.rest;
  ::widened(held, share);
  for (Whole one = 0; one < held.rest.pictures.size(); ++one)
    ::parted(moving, held.rest.pictures[one], held.body.pictures[one]);
  for (const Whole number : held.layers) {
    const Tiles &tiles = layer(held.body.pictures.front(), number).tiles;
    held.boxes.push_back(drawn(tiles, share));
  }
}
