// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.effects.hpp"

#include <algorithm>

#include "../recipe.hpp"
#include "composite.effects.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::EFFECTS::Source;

constexpr Whole MOST = 8;

auto shaded(const Layer &layer, Whole tile) -> Shade {
  if (!layer.mask || !layer.facts.masked) return whole();
  return shade(*layer.mask, tile);
}

void gathered(
  const Picture &picture, const Layer &layer, Whole tile, Source &source) {
  const Integer wide = Integer(across(picture.size));
  const Integer high = Integer(tiles(picture.size)) / wide;
  const Integer x = Integer(tile) % wide, y = Integer(tile) / wide;
  const Integer far = Integer(source.reach);
  for (Integer row = y - far; row <= y + far; ++row)
    for (Integer at = x - far; at <= x + far; ++at) {
      const Flag in = at >= 0 && row >= 0 && at < wide && row < high;
      const Whole one = Whole(row * wide + at);
      source.tiles.push_back(
        in ? COMPOSITE::own(picture, layer, one) : nullptr);
      source.shades.push_back(in ? ::shaded(layer, one) : nullptr);
    }
}

auto sourced(const Picture &picture, const Layer &layer, Whole tile) -> Source {
  Source source{
    .size = picture.size,
    .level = picture.level,
    .reach = COMPOSITE::EFFECTS::reach(layer, picture.level),
    .effects = layer.effects,
    .density = layer.facts.density,
    .fill = layer.facts.fill,
    .plain = layer.facts.blend == NORMAL};
  ::gathered(picture, layer, tile, source);
  return source;
}

}  // namespace

auto PHOTO::COMPOSITE::EFFECTS::styled(const Layer &layer) -> Flag {
  if (layer.form == GROUP || layer.form == ADJUSTMENT) return false;
  return std::ranges::any_of(layer.effects, [](const Rule &rule) {
    return RECIPE::STYLE::shown(*rule);
  });
}

auto PHOTO::COMPOSITE::EFFECTS::reach(const Layer &layer, Whole level)
  -> Whole {
  Whole most = 0;
  for (const Rule &rule : layer.effects)
    if (RECIPE::STYLE::shown(*rule))
      most =
        std::max(most, RECIPE::STYLE::row(rule->name)->reach(*rule, level));
  return (most + SIDE - 1) / SIDE;
}

auto PHOTO::COMPOSITE::EFFECTS::made(
  const Picture &picture, const Layer &layer, Whole tile, Memory *memory)
  -> Made {
  Source source = ::sourced(picture, layer, tile);
  if (memory == nullptr) return fresh(source, tile);
  const auto found = std::ranges::find(*memory, layer.number, &Kept::layer);
  if (found != memory->end()) {
    if (found->source == source) return found->made;
    memory->erase(found);
  }
  if (memory->size() >= ::MOST) memory->erase(memory->begin());
  Made made = fresh(source, tile);
  memory->push_back({layer.number, std::move(source), made});
  return made;
}
