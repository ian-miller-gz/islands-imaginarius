// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "composite.changed.internal.hpp"
#include "composite.stack.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::COMPOSITE;
using namespace PHOTO::COMPOSITE::WALK;

constexpr Float FULL = PALETTE::WHOLE;

void plain(Walk &walk, const Layer &layer, Float weight, Flag atop) {
  const Tile tile = own(walk.picture, layer, walk.tile);
  const Float fill = Float(layer.facts.fill) / ::FULL;
  if (!tile || fill == 0.0f) return;
  Shade mask =
    layer.mask && layer.facts.masked ? shade(*layer.mask, walk.tile) : whole();
  static const Shade none = std::make_shared<const Cells>(Cells{});
  if (!mask) mask = none;
  walk.made.sheets.push_back(
    {.tile = tile,
     .mask = mask == whole() ? nullptr : mask,
     .density = layer.facts.density,
     .blend = layer.facts.blend,
     .weight = weight * fill,
     .atop = atop});
}

void bodied(
  Walk &walk, const Layer &layer, EFFECTS::Made made, Children over,
  Sheet close) {
  const Float fill = Float(layer.facts.fill) / ::FULL;
  walk.made.sheets.push_back({.act = OPEN});
  if (fill > 0.0f)
    walk.made.sheets.push_back({.tile = made.bare, .weight = fill});
  for (const Child &one : over)
    if (const Layer &its = walk.picture.layers[one.place]; seen(its))
      laid(walk, one, {its.facts.blend, weight(its), true});
  for (Sheet &sheet : made.within) walk.made.sheets.push_back(std::move(sheet));
  close.act = CLOSE;
  close.mask = made.shape == whole() ? nullptr : made.shape;
  close.blend = layer.facts.blend;
  walk.made.sheets.push_back(std::move(close));
}

}  // namespace

void PHOTO::COMPOSITE::WALK::styled(
  Walk &walk, const Child &child, Children over, const How &how) {
  const Layer &layer = walk.picture.layers[child.place];
  if (layer.number == walk.picture.aimed)
    walk.made.mark = walk.made.sheets.size();
  EFFECTS::Made made =
    EFFECTS::made(walk.picture, layer, walk.tile, walk.aid.memory);
  const Float opacity = Float(layer.facts.opacity) / ::FULL;
  const Flag held =
    opacity < 1.0f && !made.beneath.empty() && layer.facts.blend != DISSOLVE;
  const Float weight = held ? 1.0f : opacity;
  if (held) walk.made.sheets.push_back({.act = SAVE});
  for (Sheet &sheet : made.beneath) {
    sheet.weight *= weight;
    sheet.atop = how.atop;
    walk.made.sheets.push_back(std::move(sheet));
  }
  if (made.within.empty() && over.empty())
    ::plain(walk, layer, weight, how.atop);
  else if (made.shape)
    ::bodied(
      walk, layer, std::move(made), over, {.weight = weight, .atop = how.atop});
  if (held) walk.made.sheets.push_back({.act = CLOSE, .weight = opacity});
}
