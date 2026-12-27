// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto alone(const Picture &picture, const Layer &layer) -> Flag {
  return picture.face == MASK && layer.number == picture.aimed && layer.mask &&
         !layer.facts.linked;
}

auto barred(const Layer &layer, Flag even) -> Bar {
  Bar bar;
  bar.locked = layer.facts.locked || layer.facts.place;
  bar.made =
    !even && (layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE);
  if (bar.locked || bar.made) bar.layer = layer.number;
  return bar;
}

}  // namespace

auto PHOTO::TOOLS::POSE::bodied(const Picture &picture, const Layer &layer)
  -> Flag {
  return !::alone(picture, layer) &&
         (layer.form == PICTURE::PIXEL || layer.form == PICTURE::TYPE ||
          layer.form == PICTURE::SHAPE);
}

auto PHOTO::TOOLS::POSE::veiled(const Picture &picture, const Layer &layer)
  -> Flag {
  return layer.mask && (layer.facts.linked || ::alone(picture, layer));
}

auto PHOTO::TOOLS::POSE::edged(const Layer &layer) -> Flag {
  return layer.form == ADJUSTMENT || layer.form == FILL;
}

auto PHOTO::TOOLS::POSE::spanned(const Picture &picture) -> Vector<Whole> {
  Vector<Flag> taken(picture.layers.size(), false);
  const auto take = [&](Whole layer) {
    const auto [from, count] = TREE::span(picture, layer);
    for (Whole one = from; one < from + count; ++one) taken[one] = true;
  };
  take(picture.aimed);
  for (const Whole layer : picture.chosen) take(layer);
  Vector<Whole> numbers;
  for (Whole one = 0; one < taken.size(); ++one)
    if (taken[one]) numbers.push_back(picture.layers[one].number);
  return numbers;
}

auto PHOTO::TOOLS::POSE::taking(const Picture &picture, const Wish &wish)
  -> Taking {
  if (wish.outline || picture.face == QUICK) return OUTLINE;
  if (picture.piece) return LOOSE;
  return picture.selection ? CHOSEN : LAYERS;
}

auto PHOTO::TOOLS::POSE::barred(
  const Picture &picture, const Wish &wish, Flag even) -> Bar {
  const Taking what = taking(picture, wish);
  if (what == OUTLINE) return {};
  if (what != LAYERS) {
    const Bar bar = PICTURE::barred(picture, picture.aimed);
    return bar.layer != NONE ? bar
                             : ::barred(layer(picture, picture.aimed), true);
  }
  for (const Whole number : spanned(picture))
    if (const Bar bar = ::barred(layer(picture, number), even);
        bar.layer != NONE)
      return bar;
  return {};
}
