// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.tree.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto over(const Picture &picture, const Layer &layer) -> const Layer * {
  if (layer.facts.group == 0) return nullptr;
  const Whole found = place(picture, layer.facts.group);
  return found == NONE ? nullptr : &picture.layers[found];
}

}  // namespace

auto PHOTO::PICTURE::TREE::span(const Picture &picture, Whole layer) -> Span {
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE) return {};
  Vector<Whole> groups;
  if (picture.layers[place].form == GROUP) groups.push_back(layer);
  Whole from = place;
  for (; from > 0; --from) {
    const Layer &next = picture.layers[from - 1];
    if (std::ranges::find(groups, next.facts.group) == groups.end()) break;
    if (next.form == GROUP) groups.push_back(next.number);
  }
  return {from, place - from + 1};
}

auto PHOTO::PICTURE::TREE::depth(const Picture &picture, Whole layer) -> Whole {
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE) return 0;
  Whole depth = 0;
  const Layer *held = ::over(picture, picture.layers[place]);
  for (; held != nullptr && depth < LAYERS; held = ::over(picture, *held))
    ++depth;
  return depth;
}

auto PHOTO::PICTURE::TREE::shown(const Picture &picture, const Layer &layer)
  -> Flag {
  const Layer *held = &layer;
  for (Whole each = 0; held != nullptr && each < LAYERS; ++each) {
    if (!held->facts.shown) return false;
    held = ::over(picture, *held);
  }
  return true;
}

auto PHOTO::PICTURE::TREE::shown(const Picture &picture, Whole layer) -> Flag {
  const Whole place = PICTURE::place(picture, layer);
  return place != NONE && shown(picture, picture.layers[place]);
}

auto PHOTO::PICTURE::TREE::base(const Picture &picture, Whole layer) -> Whole {
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE || !picture.layers[place].facts.clipped) return 0;
  const Whole group = picture.layers[place].facts.group;
  for (Whole below = place; below > 0; --below) {
    const Layer &one = picture.layers[below - 1];
    if (one.number == group) return 0;
    if (one.facts.group == group && !one.facts.clipped) return one.number;
  }
  return 0;
}

auto PHOTO::PICTURE::TREE::agreed(const Picture &picture) -> Flag {
  Vector<Whole> open;
  for (Whole left = picture.layers.size(); left > 0; --left) {
    const Layer &layer = picture.layers[left - 1];
    while (!open.empty() && open.back() != layer.facts.group) open.pop_back();
    if (open.empty() && layer.facts.group != 0) return false;
    if (layer.form == GROUP) open.push_back(layer.number);
  }
  return true;
}
