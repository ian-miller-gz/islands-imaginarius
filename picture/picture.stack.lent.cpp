// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto twinned(const Picture &picture, Whole layer, STACK::Origins &origins)
  -> Vector<Layer> {
  Picture seen = picture;
  Vector<Layer> made = STACK::parted(picture, {layer}).taken;
  Map<Whole, Whole> numbers;
  for (Layer &one : made) {
    const Whole old = one.number;
    one = STACK::twin(seen, old);
    numbers[old] = one.number;
    origins[one.number] = old;
    seen.layers.push_back(one);
    ++seen.next;
  }
  for (Layer &one : made)
    if (const auto found = numbers.find(one.facts.group);
        found != numbers.end())
      one.facts.group = found->second;
  return made;
}

}  // namespace

auto PHOTO::PICTURE::STACK::lent(const Picture &picture, Whole layer, Whole gap)
  -> Edit {
  Origins origins;
  Parted parted{::twinned(picture, layer, origins), picture.layers};
  if (parted.taken.empty() || parted.taken.size() + parted.left.size() > MOST)
    return edit(STACKED, picture, picture, ACT::TWIN);
  const Whole group = below(picture.layers, gap);
  const Whole twin = parted.taken.back().number;
  Picture after = placed(picture, std::move(parted), gap, group, {twin});
  aim(after, twin, {}, BODY);
  return landed(picture, std::move(after), ACT::TWIN, origins);
}

auto PHOTO::PICTURE::STACK::doubled(const Picture &picture, Whole layer)
  -> Edit {
  return lent(picture, layer, row(picture, layer));
}

auto PHOTO::PICTURE::STACK::twins(
  const Picture &picture, const Vector<Whole> &layers) -> Edit {
  Picture after = picture;
  Vector<Whole> made;
  Whole aimed = 0;
  for (const Whole layer : TREE::roots(picture, layers)) {
    Edit edit = doubled(after, layer);
    if (none(edit)) return PICTURE::edit(STACKED, picture, picture, ACT::TWIN);
    after = std::move(edit.after);
    made.push_back(after.aimed);
    if (layer == picture.aimed || aimed == 0) aimed = after.aimed;
  }
  if (!made.empty()) aim(after, aimed, std::move(made), BODY);
  return edit(STACKED, picture, std::move(after), ACT::TWIN);
}
