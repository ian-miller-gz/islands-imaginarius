// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "composite.changed.internal.hpp"
#include "composite.sheet.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::Layers;
using COMPOSITE::Marks;
using COMPOSITE::Middle;

auto shaded(const Layer &layer, Whole tile) -> Shade {
  if (!layer.mask || !layer.facts.masked) return whole();
  return shade(*layer.mask, tile);
}

void touched(
  const Picture &after, const Layer &old, const Layer &now, Marks &marks) {
  Marks own(marks.size());
  for (Whole tile = 0; tile < marks.size(); ++tile)
    own[tile] = at(old.tiles, tile) != at(now.tiles, tile) ||
                ::shaded(old, tile) != ::shaded(now, tile);
  COMPOSITE::reached(after, now, std::move(own), marks);
}

void named(
  const Picture &picture, Layers layers, Marks &marks, Flag styled = false) {
  for (const Layer &layer : layers)
    if (COMPOSITE::seen(layer))
      COMPOSITE::drawn(
        picture, Whole(&layer - picture.layers.data()), marks, styled);
}

void paired(
  const Picture &before, const Picture &after, const Middle &middle,
  Marks &marks) {
  for (Whole each = 0; each < middle.after.size(); ++each) {
    const Layers old = middle.before.subspan(each, 1);
    const Layers now = middle.after.subspan(each, 1);
    if (!COMPOSITE::alike(old.front(), now.front())) {
      ::named(before, old, marks);
      ::named(after, now, marks);
    } else if (COMPOSITE::seen(now.front())) {
      ::touched(after, old.front(), now.front(), marks);
    }
  }
}

void moved(
  const Picture &before, const Picture &after, const Middle &middle,
  Marks &marks) {
  Marks laid(marks.size());
  ::named(before, middle.before, laid, true);
  ::named(after, middle.after, laid, true);
  ::named(before, middle.before, marks);
  ::named(after, middle.after, marks);
  const COMPOSITE::Aid bare{.bare = true};
  for (Whole tile = 0; tile < marks.size(); ++tile)
    if (marks[tile] && !laid[tile])
      marks[tile] = COMPOSITE::program(before, tile, {}, bare).sheets !=
                    COMPOSITE::program(after, tile, {}, bare).sheets;
}

auto lone(const Middle &middle, Whole aimed) -> Flag {
  const auto &[before, after] = middle;
  return before.size() == 1 && after.size() == 1 &&
         after.front().number == aimed &&
         COMPOSITE::alike(before.front(), after.front());
}

}  // namespace

auto PHOTO::COMPOSITE::changed(const Picture &before, const Picture &after)
  -> Change {
  const Flag resized = before.size != after.size;
  const Middle middle = COMPOSITE::parted(before, after);
  Marks marks(tiles(after.size), resized);
  if (!resized && !(middle.before.empty() && middle.after.empty())) {
    const Flag even = std::ranges::equal(
      middle.before, middle.after, {}, &Layer::number, &Layer::number);
    (even ? ::paired : ::moved)(before, after, middle, marks);
    loosened(before, after, marks);
    covered(before, middle.before, marks);
    covered(after, middle.after, marks);
  }
  Change change;
  change.aimed = !resized && ::lone(middle, after.aimed);
  for (Whole tile = 0; tile < marks.size(); ++tile)
    if (marks[tile]) change.tiles.push_back(tile);
  return change;
}
