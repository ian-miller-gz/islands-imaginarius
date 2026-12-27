// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "composite.changed.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto pieced(const Picture &before, const Picture &after, const Layer &layer)
  -> Flag {
  const auto over = [&](const Picture &picture) {
    return picture.piece && picture.piece->layer == layer.number;
  };
  return before.piece != after.piece && (over(before) || over(after));
}

}  // namespace

auto PHOTO::COMPOSITE::seen(const Layer &layer) -> Flag {
  return layer.facts.shown && layer.facts.opacity != 0 &&
         (layer.facts.fill != 0 || EFFECTS::styled(layer));
}

auto PHOTO::COMPOSITE::laid(const Layer &one, const Layer &other) -> Flag {
  const Facts &mine = one.facts, &its = other.facts;
  return one.form == other.form && one.rule == other.rule &&
         one.effects == other.effects && mine.opacity == its.opacity &&
         mine.fill == its.fill && mine.blend == its.blend &&
         mine.group == its.group && mine.clipped == its.clipped &&
         mine.masked == its.masked && mine.density == its.density;
}

auto PHOTO::COMPOSITE::alike(const Layer &one, const Layer &other) -> Flag {
  const Facts &mine = one.facts, &its = other.facts;
  if (
    one.number != other.number || mine.shown != its.shown ||
    mine.group != its.group || mine.clipped != its.clipped)
    return false;
  if (!seen(one) && !seen(other)) return one.form == other.form;
  return laid(one, other);
}

void PHOTO::COMPOSITE::covered(
  const Picture &picture, Layers layers, Marks &marks) {
  if (!picture.piece) return;
  const auto found =
    std::ranges::find(layers, picture.piece->layer, &Layer::number);
  if (found == layers.end()) return;
  Marks own(marks.size());
  for (const Whole tile : PIECE::reached(*picture.piece, picture.size))
    own[tile] = true;
  reached(picture, *found, std::move(own), marks);
}

auto PHOTO::COMPOSITE::parted(const Picture &before, const Picture &after)
  -> Middle {
  const auto same = [&](const Layer &one, const Layer &other) {
    if (!alike(one, other)) return false;
    return !seen(one) ||
           (one.tiles.table == other.tiles.table && one.mask == other.mask &&
            !::pieced(before, after, one));
  };
  Middle middle{before.layers, after.layers};
  auto &[one, other] = middle;
  while (!one.empty() && !other.empty() && same(one.front(), other.front())) {
    one = one.subspan(1);
    other = other.subspan(1);
  }
  while (!one.empty() && !other.empty() && same(one.back(), other.back())) {
    one = one.first(one.size() - 1);
    other = other.first(other.size() - 1);
  }
  return middle;
}
