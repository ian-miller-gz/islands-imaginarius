// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto PHOTO::PICTURE::STACK::grouped(
  const Picture &picture, const Vector<Whole> &layers) -> Edit {
  const Vector<Whole> roots = TREE::roots(picture, layers);
  if (roots.empty() || picture.layers.size() >= MOST)
    return edit(STACKED, picture, picture, ACT::GROUP);
  const Whole top = place(picture, roots.back());
  Layer group = holding(picture);
  group.facts.group = picture.layers[top].facts.group;
  Parted parted = STACK::parted(picture, roots);
  for (Layer &layer : parted.taken)
    if (std::ranges::contains(roots, layer.number))
      layer.facts.group = group.number;
  parted.taken.push_back(group);
  Picture after = placed(
    picture, std::move(parted), row(picture, roots.back()), group.facts.group,
    {group.number});
  aim(after, group.number, {}, BODY);
  return landed(picture, std::move(after), ACT::GROUP);
}

auto PHOTO::PICTURE::STACK::ungrouped(const Picture &picture, Whole group)
  -> Edit {
  const Whole place = PICTURE::place(picture, group);
  if (
    place == NONE || picture.layers[place].form != GROUP ||
    picture.layers.size() == 1)
    return edit(STACKED, picture, picture, ACT::UNGROUP);
  Picture after = picture;
  Vector<Whole> freed = STACK::freed(after, group);
  const Whole next = after.layers[place == 0 ? 0 : place - 1].number;
  aim(after, freed.empty() ? next : freed.front(), std::move(freed), BODY);
  return landed(picture, std::move(after), ACT::UNGROUP);
}
