// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "composite.beneath.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto held(const Picture &picture, Whole layer) -> Whole {
  const Whole base = TREE::base(picture, layer);
  if (base == 0) return 0;
  const Layer &one = PICTURE::layer(picture, base);
  return one.form == ADJUSTMENT && one.facts.shown ? 0 : base;
}

auto apart(const Picture &picture, const Layer &group) -> Flag {
  if (group.facts.blend != PASS || ::held(picture, group.number) != 0)
    return true;
  return std::ranges::any_of(picture.layers, [&](const Layer &one) {
    return one.facts.shown && TREE::base(picture, one.number) == group.number;
  });
}

auto ground(const Picture &picture, const Layer &layer) -> Whole {
  for (Whole group = layer.facts.group; group != 0;) {
    const Layer &held = PICTURE::layer(picture, group);
    if (::apart(picture, held)) return group;
    group = held.facts.group;
  }
  return 0;
}

auto freed(const Picture &from, Layer layer, Whole gone) -> Layer {
  if (layer.facts.clipped && TREE::base(from, layer.number) == 0)
    layer.facts.clipped = false;
  if (PICTURE::place(from, layer.facts.group) >= gone) layer.facts.group = 0;
  return layer;
}

void based(Picture &made, const Picture &from, Whole base, Whole place) {
  const auto [first, count] = TREE::span(from, base);
  for (Whole one = first; one < place; ++one)
    made.layers.push_back(::freed(from, from.layers[one], place));
  made.layers[count - 1].effects.clear();
  Facts &facts = made.layers[count - 1].facts;
  facts.opacity = facts.fill = PALETTE::WHOLE;
  facts.shown = true;
}

}  // namespace

auto PHOTO::COMPOSITE::beneath(const Picture &picture, Whole layer) -> Picture {
  Picture made = picture;
  made.layers.clear();
  made.chosen.clear();
  const Whole place = TREE::span(picture, layer).from;
  if (const Whole base = ::held(picture, layer); base != 0) {
    ::based(made, picture, base, place);
  } else if (PICTURE::place(picture, layer) != NONE) {
    const Whole round = ::ground(picture, PICTURE::layer(picture, layer));
    const Whole from = round == 0 ? 0 : TREE::span(picture, round).from;
    for (Whole one = from; one < place; ++one)
      made.layers.push_back(::freed(picture, picture.layers[one], place));
  }
  if (made.layers.empty()) made.layers = {STACK::blank(picture)};
  made.aimed = made.layers.back().number;
  if (made.face != QUICK) made.face = BODY;
  return made;
}
