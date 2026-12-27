// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto PHOTO::PICTURE::STACK::added(const Picture &picture, const Layer &layer)
  -> Edit {
  if (picture.layers.size() >= MOST)
    return edit(STACKED, picture, picture, ACT::NEW);
  Picture after = picture;
  const Whole under =
    std::min(PICTURE::place(picture, picture.aimed), picture.layers.size() - 1);
  const Layer &aimed = picture.layers[under];
  const Integer at = Integer(under) + (aimed.form == GROUP ? 0 : 1);
  const auto stood = after.layers.insert(after.layers.begin() + at, layer);
  stood->facts.group = TREE::group(picture, aimed.number);
  joined(picture, after, {layer.number});
  aim(after, layer.number, {}, BODY);
  after.next = std::max(picture.next, layer.number + 1);
  return landed(picture, std::move(after), ACT::NEW);
}

auto PHOTO::PICTURE::STACK::beside(
  const Picture &picture, Whole layer, Integer up) -> Whole {
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE) return layer;
  const Integer last = Integer(picture.layers.size()) - 1;
  const Integer next = std::clamp<Integer>(Integer(place) + up, 0, last);
  return picture.layers[Whole(next)].number;
}

auto PHOTO::PICTURE::STACK::row(const Picture &picture, Whole layer) -> Whole {
  const Whole place = PICTURE::place(picture, layer);
  return place == NONE ? NONE : picture.layers.size() - 1 - place;
}

auto PHOTO::PICTURE::STACK::layer(const Picture &picture, Whole row) -> Whole {
  const Whole count = picture.layers.size();
  return row < count ? picture.layers[count - 1 - row].number : 0;
}
