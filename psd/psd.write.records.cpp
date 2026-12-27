// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using PICTURE::Layer, PICTURE::Picture;

constexpr STRING::Hot END = "</Layer group>";
auto laned(const Layer *layer) -> Vector<Channel> {
  Vector<Channel> all;
  for (const Integer id : {ALPHA, Integer{0}, Integer{1}, Integer{2}})
    all.push_back({id, {}});
  if (layer != nullptr && layer->mask) all.push_back({VEIL, {}});
  return all;
}

auto bottom() -> Record {
  Record record;
  record.facts.name = ::END;
  record.blocks = blocks(::END);
  record.channels = ::laned(nullptr);
  return record;
}

auto record(const Picture &picture, Whole place) -> Record {
  const Layer &layer = picture.layers[place];
  const PICTURE::Window all = PICTURE::BEYOND::window(layer);
  Record record{
    .place = place,
    .facts = layer.facts,
    .wide = PICTURE::BEYOND::wide(layer, all),
    .from = all.from};
  record.box = box(record.wide.tiles);
  PICTURE::Facts &facts = record.facts;
  if (const Whole base = PICTURE::TREE::base(picture, layer.number); base != 0)
    facts.clipped = facts.clipped && stated(PICTURE::layer(picture, base));
  if (layer.mask) record.veil = veiled(*record.wide.mask);
  record.channels = ::laned(&layer);
  record.blocks = blocks(layer, facts);
  if (facts.blend == PICTURE::PASS) facts.blend = PICTURE::NORMAL;
  return record;
}

}  // namespace

auto PHOTO::PSD::records(const Picture &picture) -> Vector<Record> {
  Vector<Record> made;
  Vector<Whole> opens(picture.layers.size(), 0);
  for (const Layer &layer : picture.layers)
    if (layer.form == PICTURE::GROUP)
      ++opens[PICTURE::TREE::span(picture, layer.number).from];
  for (Whole place = 0; place < picture.layers.size(); ++place) {
    made.insert(made.end(), opens[place], ::bottom());
    if (stated(picture.layers[place])) made.push_back(::record(picture, place));
  }
  return made;
}
