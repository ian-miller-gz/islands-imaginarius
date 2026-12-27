// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto locked(const Picture &picture, Whole root, Flag members) -> Flag {
  const auto [from, count] = TREE::span(picture, root);
  if (!members) return PICTURE::layer(picture, root).facts.locked;
  for (Whole each = from; each < from + count; ++each)
    if (picture.layers[each].facts.locked) return true;
  return false;
}

auto cut(Picture &picture, const Vector<Whole> &roots, Flag members) -> Whole {
  Whole lowest = NONE;
  for (const Whole root : roots) {
    const auto [from, count] = TREE::span(picture, root);
    const Whole entry = from + count - 1;
    const Flag stay = !members && picture.layers[entry].form == GROUP;
    lowest = std::min(lowest, stay ? entry : from);
    if (stay) {
      static_cast<void>(STACK::freed(picture, root));
      continue;
    }
    const auto first = picture.layers.begin() + Integer(from);
    picture.layers.erase(first, first + Integer(count));
  }
  return lowest;
}

}  // namespace

auto PHOTO::PICTURE::STACK::freed(Picture &picture, Whole group)
  -> Vector<Whole> {
  const Whole entry = PICTURE::place(picture, group);
  const Facts facts = picture.layers[entry].facts;
  Vector<Whole> freed;
  for (Layer &layer : picture.layers) {
    if (layer.facts.group != group) continue;
    layer.facts.group = facts.group;
    layer.facts.shown = layer.facts.shown && facts.shown;
    layer.facts.clipped = layer.facts.clipped || facts.clipped;
    freed.insert(freed.begin(), layer.number);
  }
  picture.layers.erase(picture.layers.begin() + Integer(entry));
  return freed;
}

auto PHOTO::PICTURE::STACK::removed(
  const Picture &picture, const Vector<Whole> &layers, Flag members) -> Edit {
  const Vector<Whole> roots = TREE::roots(picture, layers);
  Picture after = picture;
  if (std::ranges::none_of(
        roots, [&](Whole root) { return ::locked(picture, root, members); })) {
    const Whole lowest = ::cut(after, roots, members);
    if (after.layers.empty()) after = picture;
    if (PICTURE::place(after, picture.aimed) == NONE)
      aim(after, after.layers[std::max(lowest, Whole{1}) - 1].number, {}, BODY);
  }
  return landed(picture, std::move(after), ACT::GONE);
}

auto PHOTO::PICTURE::STACK::removed(const Picture &picture, Whole layer)
  -> Edit {
  return removed(picture, {layer}, true);
}
