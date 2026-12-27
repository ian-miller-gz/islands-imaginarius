// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <tuple>
#include <utility>

#include "../cartridge.hpp"
#include "composite.changed.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::Marks;

auto spared(const Layer &layer, Whole tile) -> Flag {
  return layer.mask && layer.facts.masked &&
         layer.facts.density == PALETTE::WHOLE && !shade(*layer.mask, tile);
}

void alone(const Picture &picture, const Layer &layer, Marks &marks) {
  if (layer.form == GROUP) return;
  const Flag adjusts = layer.form == ADJUSTMENT;
  if (!adjusts && !layer.tiles.table) return;
  Marks own(marks.size());
  for (Whole tile = 0; tile < marks.size(); ++tile)
    own[tile] =
      adjusts ? !::spared(layer, tile) : at(layer.tiles, tile) != nullptr;
  COMPOSITE::reached(picture, layer, std::move(own), marks);
}

auto hung(const Picture &picture, Whole layer)
  -> std::tuple<Whole, Flag, Flag> {
  const Whole base = TREE::base(picture, layer);
  if (base == 0) return {0, true, false};
  const Layer &under = PICTURE::layer(picture, base);
  return {base, under.facts.shown, under.form == ADJUSTMENT};
}

auto bears(const Picture &picture, Whole group) -> Flag {
  return std::ranges::any_of(picture.layers, [&](const Layer &layer) {
    return layer.facts.clipped && COMPOSITE::seen(layer) &&
           TREE::base(picture, layer.number) == group;
  });
}

auto turned(const Picture &before, const Picture &after, const Layer &layer)
  -> Flag {
  if (layer.form == GROUP && layer.facts.blend == PASS)
    if (::bears(before, layer.number) != ::bears(after, layer.number))
      return true;
  return layer.facts.clipped &&
         ::hung(before, layer.number) != ::hung(after, layer.number);
}

}  // namespace

void PHOTO::COMPOSITE::drawn(
  const Picture &picture, Whole place, Marks &marks, Flag styled) {
  const Layer &layer = picture.layers[place];
  const auto [from, count] = layer.form == GROUP
                               ? TREE::span(picture, layer.number)
                               : TREE::Span{place, 1};
  for (Whole each = from; each < from + count; ++each)
    if (!styled || EFFECTS::styled(picture.layers[each]))
      ::alone(picture, picture.layers[each], marks);
}

void PHOTO::COMPOSITE::loosened(
  const Picture &before, const Picture &after, Marks &marks) {
  for (Whole each = 0; each < after.layers.size(); ++each) {
    const Layer &layer = after.layers[each];
    const Whole old = PICTURE::place(before, layer.number);
    if (old == NONE || !::turned(before, after, layer)) continue;
    drawn(before, old, marks);
    drawn(after, each, marks);
  }
}
