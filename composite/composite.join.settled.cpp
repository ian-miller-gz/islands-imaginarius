// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::JOIN::Answer;

auto hung(const Picture &picture, const Vector<Whole> &layers) -> Flag {
  const Vector<Whole> roots = TREE::roots(picture, layers);
  const Whole base = TREE::base(picture, roots.front());
  return base != 0 && std::ranges::all_of(roots, [&](Whole layer) {
           return TREE::base(picture, layer) == base;
         });
}

auto left(const Picture &before, const Picture &after, const Layer &layer)
  -> Flag {
  const auto holds = [&layer](const Picture &picture) {
    return std::ranges::any_of(picture.layers, [&layer](const Layer &one) {
      return one.facts.group == layer.number;
    });
  };
  return layer.form == GROUP && holds(before) && !holds(after);
}

void emptied(const Picture &before, Picture &after) {
  for (Whole each = after.layers.size(); each > 0; --each)
    std::erase_if(after.layers, [&, seen = after](const Layer &layer) {
      return ::left(before, seen, layer);
    });
}

void released(const Picture &before, Picture &after, const Answer &answer) {
  Vector<Whole> loose;
  for (const Layer &layer : after.layers) {
    const Whole old = TREE::base(before, layer.number);
    const Whole now = TREE::base(after, layer.number);
    const Flag gone = std::ranges::contains(answer.layers, old) ||
                      place(after, old) == PHOTO::NONE;
    if (now == 0 || (old != 0 && now != (gone ? answer.into : old)))
      loose.push_back(layer.number);
  }
  for (Layer &layer : after.layers)
    if (std::ranges::contains(loose, layer.number)) layer.facts.clipped = false;
}

auto seated(
  const Picture &picture, const Answer &answer, Whole group, Flag clipped)
  -> Whole {
  const auto [from, count] = TREE::span(
    picture, COMPOSITE::JOIN::outermost(picture, answer.into, group));
  if (answer.into == answer.layers.front()) return from;
  Whole seat = from + count;
  for (Whole place = seat; place < picture.layers.size() && !clipped; ++place) {
    const Layer &next = picture.layers[place];
    if (next.facts.group != group) continue;
    const Whole base = TREE::base(picture, next.number);
    if (base == 0 || std::ranges::contains(answer.layers, base)) break;
    seat = place + 1;
  }
  return seat;
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::settled(
  const Picture &picture, const Answer &answer, Layer made) -> Picture {
  const auto &layers = answer.layers;
  const Whole group = common(picture, layers);
  made.facts.group = group;
  made.facts.clipped = ::hung(picture, layers);
  const Whole seat = ::seated(picture, answer, group, made.facts.clipped);
  Picture after = picture;
  after.layers.clear();
  for (Whole place = 0; place <= picture.layers.size(); ++place) {
    if (place == seat) after.layers.push_back(made);
    if (
      place < picture.layers.size() &&
      !std::ranges::contains(layers, picture.layers[place].number))
      after.layers.push_back(picture.layers[place]);
  }
  ::emptied(picture, after);
  ::released(picture, after, answer);
  return after;
}
