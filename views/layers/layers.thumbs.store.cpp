// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "layers.lines.hpp"
#include "layers.thumbs.hpp"

auto PHOTO::VIEWS::LAYERS::THUMBS::store() -> Store & {
  static Store now;
  return now;
}

auto PHOTO::VIEWS::LAYERS::THUMBS::found(
  Whole document, Whole layer, PICTURE::Face face) -> Whole {
  const auto &slots = store().slots;
  const auto at = std::ranges::find_if(slots, [=](const Slot &slot) {
    return layer != 0 && slot.document == document && slot.layer == layer &&
           slot.face == face;
  });
  return at == slots.end() ? NONE : Whole(at - slots.begin());
}

auto PHOTO::VIEWS::LAYERS::THUMBS::corner(Whole slot) -> PICTURE::Cell {
  const Whole side = store().side, across = WIDE / side;
  return {Integer(slot % across * side), Integer(slot / across * side)};
}

auto PHOTO::VIEWS::LAYERS::THUMBS::showing() -> Vector<PICTURE::TREE::Line> {
  Vector<PICTURE::TREE::Line> found;
  const Vector<PICTURE::TREE::Line> &all = lines();
  const Whole first = GUI::GET::first(GET::page(), LIST);
  const Whole window = GUI::GET::window(GET::page(), LIST);
  const Whole last = std::min(first + window, all.size());
  for (Whole line = first; line < last; ++line) found.push_back(all[line]);
  return found;
}
