// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::COMPOSITE::JOIN;

constexpr STRING::Hot SEVERAL = "act.merge.layers";
constexpr STRING::Hot VISIBLE = "act.merge.visible";
constexpr STRING::Hot STAMPED = "act.merge.stamp", FLAT = "act.merge.flat";

auto plain(const Layer &layer) -> Flag {
  return layer.facts.opacity == PALETTE::WHOLE &&
         layer.facts.fill == PALETTE::WHOLE && layer.facts.blend == NORMAL &&
         layer.form == PIXEL && !layer.mask && layer.effects.empty();
}

auto open(const Picture &picture, const Layer &layer) -> Flag;

auto bears(const Picture &picture, Whole base) -> Flag {
  if (layer(picture, base).form != GROUP) return TREE::shown(picture, base);
  const auto [from, count] = TREE::span(picture, base);
  const auto first = picture.layers.begin() + Integer(from);
  return std::any_of(
    first, first + Integer(count),
    [&picture](const Layer &one) { return ::open(picture, one); });
}

auto open(const Picture &picture, const Layer &layer) -> Flag {
  if (layer.form == GROUP || !TREE::shown(picture, layer)) return false;
  for (Whole one = layer.number; one != 0;
       one = PICTURE::layer(picture, one).facts.group)
    if (const Whole base = TREE::base(picture, one);
        base != 0 && !::bears(picture, base))
      return false;
  return true;
}

auto seen(const Picture &picture) -> Vector<Whole> {
  Vector<Whole> layers;
  for (const Layer &layer : picture.layers)
    if (::open(picture, layer)) layers.push_back(layer.number);
  return layers;
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::chosen(const Picture &picture) -> Answer {
  const Vector<Whole> roots = TREE::chosen(picture);
  if (roots.size() < 2) return {.refusal = NOTHING, .act = ::SEVERAL};
  return answered(picture, roots, roots.back(), ::SEVERAL);
}

auto PHOTO::COMPOSITE::JOIN::merged(const Picture &picture) -> Answer {
  return TREE::chosen(picture).size() > 1 ? chosen(picture)
                                          : down(picture, picture.aimed);
}

auto PHOTO::COMPOSITE::JOIN::visible(const Picture &picture) -> Answer {
  const Vector<Whole> layers = ::seen(picture);
  if (
    layers.empty() ||
    (layers.size() == 1 && ::plain(layer(picture, layers.front()))))
    return {.refusal = NOTHING, .act = ::VISIBLE};
  return answered(picture, layers, layers.front(), ::VISIBLE);
}

auto PHOTO::COMPOSITE::JOIN::stamped(const Picture &picture) -> Answer {
  Vector<Whole> layers = ::seen(picture);
  if (layers.empty()) return {.refusal = NOTHING, .act = ::STAMPED};
  return {.layers = std::move(layers), .way = STAMP, .act = ::STAMPED};
}

auto PHOTO::COMPOSITE::JOIN::flat(const Picture &picture) -> Answer {
  const Vector<Whole> layers = ::seen(picture);
  if (layers.empty()) return {.refusal = NOTHING, .act = ::FLAT};
  Answer answer{
    .into = layers.front(), .way = COMPOSITE::JOIN::FLAT, .act = ::FLAT};
  for (const Layer &layer : picture.layers) {
    if (layer.facts.locked)
      return {.refusal = LOCKED, .layer = layer.number, .act = ::FLAT};
    answer.layers.push_back(layer.number);
  }
  return answer;
}
