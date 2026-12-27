// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

void aimed(const Picture &picture, Picture &after, const Vector<Whole> &roots) {
  const Whole place = PICTURE::place(picture, picture.aimed);
  for (const Whole root : roots) {
    const auto [from, count] = TREE::span(picture, root);
    if (place >= from && place < from + count) return aim(after, picture);
  }
  aim(after, roots.back(), {}, BODY);
}

}  // namespace

auto PHOTO::PICTURE::STACK::parted(
  const Picture &picture, const Vector<Whole> &roots) -> Parted {
  Vector<Flag> taken(picture.layers.size(), false);
  for (const Whole root : roots) {
    const auto [from, count] = TREE::span(picture, root);
    std::fill_n(taken.begin() + Integer(from), count, true);
  }
  Parted parted;
  for (Whole place = 0; place < taken.size(); ++place)
    (taken[place] ? parted.taken : parted.left)
      .push_back(picture.layers[place]);
  return parted;
}

auto PHOTO::PICTURE::STACK::below(const Vector<Layer> &layers, Whole rows)
  -> Whole {
  const Whole count = layers.size();
  return rows < count ? layers[count - 1 - rows].facts.group : 0;
}

auto PHOTO::PICTURE::STACK::placed(
  const Picture &picture, Parted parted, Whole rows, Whole group,
  const Vector<Whole> &roots) -> Picture {
  Picture after = picture;
  for (Layer &layer : parted.taken) {
    if (std::ranges::contains(roots, layer.number)) layer.facts.group = group;
    after.next = std::max(after.next, layer.number + 1);
  }
  const Whole count = parted.left.size();
  after.layers = std::move(parted.left);
  after.layers.insert(
    after.layers.begin() + Integer(count - std::min(rows, count)),
    std::make_move_iterator(parted.taken.begin()),
    std::make_move_iterator(parted.taken.end()));
  joined(picture, after, roots);
  return after;
}

auto PHOTO::PICTURE::STACK::carried(
  const Picture &picture, const Vector<Whole> &layers, Whole row, Whole group)
  -> Edit {
  const Vector<Whole> roots = TREE::roots(picture, layers);
  if (roots.empty()) return edit(STACKED, picture, picture, ACT::MOVE);
  Picture after = placed(picture, parted(picture, roots), row, group, roots);
  ::aimed(picture, after, roots);
  return landed(picture, std::move(after), ACT::MOVE);
}

auto PHOTO::PICTURE::STACK::moved(
  const Picture &picture, Whole layer, Whole row) -> Edit {
  return moved(picture, layer, row, below(parted(picture, {layer}).left, row));
}

auto PHOTO::PICTURE::STACK::moved(
  const Picture &picture, Whole layer, Whole row, Whole group) -> Edit {
  return carried(picture, {layer}, row, group);
}
