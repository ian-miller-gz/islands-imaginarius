// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>
#include <utility>

#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto held(const Picture &picture, Whole layer) -> Vector<Whole> {
  Vector<Whole> groups;
  for (Whole group = PICTURE::layer(picture, layer).facts.group;
       group != 0 && groups.size() < LAYERS;
       group = PICTURE::layer(picture, group).facts.group)
    groups.push_back(group);
  std::ranges::reverse(groups);
  return groups;
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::common(
  const Picture &picture, const Vector<Whole> &layers) -> Whole {
  Vector<Whole> shared = ::held(picture, layers.front());
  for (const Whole layer : layers) {
    const Vector<Whole> its = ::held(picture, layer);
    const auto apart = std::ranges::mismatch(shared, its);
    shared.erase(apart.in1, shared.end());
  }
  return shared.empty() ? 0 : shared.back();
}

auto PHOTO::COMPOSITE::JOIN::outermost(
  const Picture &picture, Whole layer, Whole group) -> Whole {
  Vector<Whole> groups = ::held(picture, layer);
  groups.push_back(layer);
  const auto over = std::ranges::find(groups, group);
  return over == groups.end() ? groups.front() : *(over + 1);
}

auto PHOTO::COMPOSITE::JOIN::apart(
  const Picture &picture, const Vector<Whole> &layers, Whole group) -> Picture {
  Vector<Whole> kept = layers;
  for (const Whole layer : layers)
    for (const Whole one : ::held(picture, layer) | std::views::reverse) {
      if (one == group || std::ranges::contains(kept, one)) break;
      kept.push_back(one);
    }
  Picture made = picture;
  std::erase_if(made.layers, [&kept](const Layer &layer) {
    return !std::ranges::contains(kept, layer.number);
  });
  for (Layer &layer : made.layers) {
    if (layer.facts.group == group) layer.facts.group = 0;
    if (!std::ranges::contains(kept, TREE::base(picture, layer.number)))
      layer.facts.clipped = false;
  }
  return made;
}
