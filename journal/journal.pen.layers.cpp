// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.parts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using PICTURE::Layer;
using PICTURE::Picture;

auto differing(const Layer &layer, const Layer &from) -> Whole {
  const auto own = [](PARTS::Own own, Flag differs) {
    return differs ? Whole(own) : 0;
  };
  return own(PARTS::FACTS, layer.facts != from.facts) |
         own(
           PARTS::TILES, layer.tiles.size != from.tiles.size ||
                           layer.tiles.table != from.tiles.table) |
         own(PARTS::FORM, layer.form != from.form) |
         own(PARTS::MASK, layer.mask != from.mask) |
         own(PARTS::RULE, layer.rule != from.rule) |
         own(PARTS::EFFECTS, layer.effects != from.effects) |
         own(PARTS::BEYOND, layer.beyond != from.beyond);
}

void beyond(PARTS::Making &making, const Layer &before, const Layer &after) {
  static const PICTURE::Beyond none;
  Bytes &out = making.out;
  BYTES::whole(out, Whole(after.beyond != nullptr));
  if (!after.beyond) return;
  const PICTURE::Beyond &old = before.beyond ? *before.beyond : none;
  const PICTURE::Beyond &now = *after.beyond;
  BYTES::integer(out, now.from.x);
  BYTES::integer(out, now.from.y);
  PARTS::table(making, old.tiles, now.tiles);
  PARTS::cover(making, old.mask, now.mask);
}

void laid(PARTS::Making &making, const Layer &layer, const Layer &from) {
  Bytes &out = making.out;
  const Whole marks = ::differing(layer, from);
  BYTES::whole(out, layer.number);
  BYTES::whole(out, marks);
  if ((marks & PARTS::FACTS) != 0) PARTS::facts(out, layer.facts);
  if ((marks & PARTS::TILES) != 0)
    PARTS::table(making, from.tiles, layer.tiles);
  if ((marks & PARTS::FORM) != 0) BYTES::whole(out, layer.form);
  if ((marks & PARTS::MASK) != 0) PARTS::cover(making, from.mask, layer.mask);
  if ((marks & PARTS::RULE) != 0) {
    BYTES::whole(out, Whole(layer.rule != nullptr));
    if (layer.rule) PARTS::rule(making, layer.rule);
  }
  if ((marks & PARTS::EFFECTS) != 0) {
    BYTES::whole(out, layer.effects.size());
    for (const PICTURE::Rule &one : layer.effects) PARTS::rule(making, one);
  }
  if ((marks & PARTS::BEYOND) != 0) ::beyond(making, from, layer);
}

}  // namespace

void PHOTO::JOURNAL::PARTS::layers(
  Making &making, const Picture &before, const Picture &after) {
  static const Layer none;
  BYTES::whole(making.out, after.layers.size());
  for (const Layer &layer : after.layers) {
    const Whole old = PICTURE::place(before, layer.number);
    ::laid(making, layer, old == NONE ? none : before.layers[old]);
  }
}
