// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.limits.hpp"
#include "journal.taken.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using BYTES::Body;
using PICTURE::Layer;
using PICTURE::Picture;

auto effects(PARTS::Taking &taking) -> Vector<PICTURE::Rule> {
  Vector<PICTURE::Rule> effects;
  for (Whole left = BYTES::whole(taking.body, 0, LIMIT::EFFECTS);
       left > 0 && taking.body.good; --left)
    effects.push_back(PARTS::rule(taking));
  return effects;
}

auto beyond(PARTS::Taking &taking) -> std::shared_ptr<const PICTURE::Beyond> {
  Body &body = taking.body;
  if (BYTES::whole(body, 0, 1) == 0) return nullptr;
  PICTURE::Beyond made;
  made.from.x = BYTES::integer(body, LIMIT::FAR);
  made.from.y = BYTES::integer(body, LIMIT::FAR);
  made.tiles = PARTS::table(taking);
  made.mask = PARTS::cover(taking);
  if (!body.good) return nullptr;
  return std::make_shared<const PICTURE::Beyond>(std::move(made));
}

auto layer(PARTS::Taking &taking, const Picture &before, const Picture &after)
  -> Layer {
  Body &body = taking.body;
  const Whole number = BYTES::whole(body, 1, after.next - 1);
  const Whole old = PICTURE::place(before, number);
  Layer layer = old == NONE ? Layer{} : before.layers[old];
  layer.number = number;
  const Whole marks = BYTES::whole(body, 0, PARTS::WHOLLY);
  if ((marks & PARTS::FACTS) != 0) layer.facts = PARTS::facts(body);
  if ((marks & PARTS::TILES) != 0) layer.tiles = PARTS::table(taking);
  if ((marks & PARTS::FORM) != 0)
    layer.form = PICTURE::Form(BYTES::whole(body, 0, PICTURE::SHAPE));
  if ((marks & PARTS::MASK) != 0) layer.mask = PARTS::cover(taking);
  if ((marks & PARTS::RULE) != 0)
    layer.rule = BYTES::whole(body, 0, 1) != 0 ? PARTS::rule(taking) : nullptr;
  if ((marks & PARTS::EFFECTS) != 0) layer.effects = ::effects(taking);
  if ((marks & PARTS::BEYOND) != 0) layer.beyond = ::beyond(taking);
  if (PICTURE::place(after, number) != NONE) BYTES::refuse(body);
  return layer;
}

}  // namespace

void PHOTO::JOURNAL::PARTS::layers(
  PARTS::Taking &taking, const Picture &before, Picture &after) {
  after.layers.clear();
  for (Whole left = BYTES::whole(taking.body, 1, PICTURE::LAYERS);
       left > 0 && taking.body.good; --left)
    after.layers.push_back(::layer(taking, before, after));
}
