// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "composite.levels.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::Half;

struct Changes {
  Vector<Patch> patches;
  Vector<Dab> dabs;
};

auto fits(const Selection &old, Size size, Channel rest) -> Cover {
  if (old && old->size == size && old->rest == rest) return *old;
  return {size, rest, nullptr};
}

auto laid(
  const Selection &old, const Selection &now, Size size,
  const Vector<Dab> &dabs) -> Selection {
  if (!now) return nullptr;
  const Flag same = old && old->size == size && old->rest == now->rest;
  if (same && dabs.empty()) return old;
  const Cover made = with(::fits(old, size, now->rest), dabs);
  return std::make_shared<const Cover>(made);
}

void lay(Layer &layer, const Layer &old, Size size, const Changes &changes) {
  const auto &[patches, dabs] = changes;
  layer.tiles = patches.empty() ? old.tiles : with(old.tiles, patches);
  layer.mask = ::laid(old.mask, layer.mask, size, dabs);
}

template <typename Each>
auto sorted(const Vector<Half> &halves, Whole layers, Each each)
  -> Vector<Changes> {
  Vector<Changes> all(layers + 1);
  for (const Half &half : halves)
    if (half.made) each(half, all[std::min(half.layer, layers)]);
  return all;
}

void changed(
  Picture &picture, const Picture &old, const Vector<Changes> &changes) {
  for (Whole at = 0; at < picture.layers.size(); ++at) {
    Layer &layer = picture.layers[at];
    ::lay(
      layer, COMPOSITE::kin(old, layer.number, picture.size), picture.size,
      changes[at]);
  }
  picture.selection =
    ::laid(old.selection, picture.selection, picture.size, changes.back().dabs);
}

}  // namespace

auto PHOTO::COMPOSITE::joined(
  const Picture &old, const Picture &now, const Vector<Half> &halves)
  -> Picture {
  Picture made = now;
  made.size = halved(now.size, 1);
  made.level = now.level + 1;
  made.piece = nullptr;
  ::changed(
    made, old,
    ::sorted(halves, now.layers.size(), [](const Half &half, Changes &changes) {
      if (half.mask || half.layer == NONE)
        changes.dabs.push_back({half.tile, half.shade});
      else
        changes.patches.push_back({half.tile, half.laid});
    }));
  return made;
}

auto PHOTO::COMPOSITE::sourced(
  const Picture &before, const Picture &now, const Vector<Half> &halves)
  -> Picture {
  Picture made = now;
  made.piece = before.piece;
  const auto taken = [&](const Half &half, Changes &changes) {
    const Layer *layer = half.layer == NONE ? nullptr : &now.layers[half.layer];
    for (const Whole tile : under(now.size, half.tile)) {
      if (tile == NONE) continue;
      if (layer != nullptr && !half.mask)
        changes.patches.push_back({tile, at(layer->tiles, tile)});
      else
        changes.dabs.push_back(
          {tile, shade(layer ? *layer->mask : *now.selection, tile)});
    }
  };
  ::changed(made, before, ::sorted(halves, now.layers.size(), taken));
  return made;
}
