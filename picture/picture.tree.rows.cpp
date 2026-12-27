// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.tree.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto PHOTO::PICTURE::TREE::roots(
  const Picture &picture, const Vector<Whole> &layers) -> Vector<Whole> {
  Vector<Whole> places, roots;
  for (const Whole layer : layers)
    if (const Whole found = place(picture, layer); found != NONE)
      places.push_back(found);
  std::ranges::sort(places, std::greater{});
  Whole from = NONE;
  for (const Whole place : places) {
    if (place >= from) continue;
    roots.push_back(picture.layers[place].number);
    from = span(picture, roots.back()).from;
  }
  std::ranges::reverse(roots);
  return roots;
}

auto PHOTO::PICTURE::TREE::chosen(const Picture &picture) -> Vector<Whole> {
  Vector<Whole> layers = picture.chosen;
  layers.push_back(picture.aimed);
  return roots(picture, layers);
}

auto PHOTO::PICTURE::TREE::group(const Picture &picture, Whole layer) -> Whole {
  const Whole found = place(picture, layer);
  if (found == NONE) return 0;
  const Layer &held = picture.layers[found];
  return held.form == GROUP ? layer : held.facts.group;
}

auto PHOTO::PICTURE::TREE::lines(
  const Picture &picture, const std::set<Whole> &folded) -> Vector<Line> {
  Vector<Line> lines;
  Map<Whole, Whole> depths;
  for (Whole left = picture.layers.size(); left > 0;) {
    const Layer &layer = picture.layers[left - 1];
    const auto over = depths.find(layer.facts.group);
    Line line{.layer = layer.number};
    line.depth = over == depths.end() ? 0 : over->second + 1;
    line.members = span(picture, layer.number).count - 1;
    line.folded = layer.form == GROUP && folded.contains(layer.number);
    depths[layer.number] = line.depth;
    left -= line.folded ? line.members + 1 : 1;
    lines.push_back(line);
  }
  return lines;
}
