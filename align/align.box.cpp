// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "align.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto shared(const Window &one, const Window &other) -> Window {
  const Window both{
    {std::max(one.from.x, other.from.x), std::max(one.from.y, other.from.y)},
    {std::min(one.to.x, other.to.x), std::min(one.to.y, other.to.y)}};
  return ALIGN::empty(both) ? Window{} : both;
}

auto boxed(const Picture &picture, Whole number, const ALIGN::Boxed &boxed)
  -> ALIGN::Box {
  ALIGN::Box made{.layer = number};
  const auto [from, count] = TREE::span(picture, number);
  for (Whole one = from; one < from + count; ++one) {
    const Layer &layer = picture.layers[one];
    made.window = ALIGN::joined(made.window, boxed(layer));
    made.held = made.held || layer.facts.locked || layer.facts.place;
  }
  return made;
}

}  // namespace

auto PHOTO::ALIGN::empty(const Window &window) -> Flag {
  return window.to.x <= window.from.x || window.to.y <= window.from.y;
}

auto PHOTO::ALIGN::joined(const Window &one, const Window &other) -> Window {
  if (empty(one)) return other;
  if (empty(other)) return one;
  return {
    {std::min(one.from.x, other.from.x), std::min(one.from.y, other.from.y)},
    {std::max(one.to.x, other.to.x), std::max(one.to.y, other.to.y)}};
}

auto PHOTO::ALIGN::box(const Layer &layer, const WORK::Share &share) -> Window {
  if (layer.form == GROUP || layer.form == ADJUSTMENT) return {};
  Window drawn = ALIGN::drawn(layer.tiles, share);
  if (layer.beyond) drawn = PICTURE::BEYOND::drawn(layer);
  if (!layer.mask || !layer.facts.masked || empty(drawn)) return drawn;
  return ::shared(drawn, PICTURE::box(*layer.mask));
}

auto PHOTO::ALIGN::boxes(
  const Picture &picture, const Vector<Whole> &layers, const Boxed &boxed)
  -> Vector<Box> {
  Vector<Box> made;
  for (const Whole number : layers) {
    const Box box = ::boxed(picture, number, boxed);
    if (!empty(box.window)) made.push_back(box);
  }
  return made;
}

auto PHOTO::ALIGN::frame(const Picture &picture, const Vector<Box> &boxes)
  -> Window {
  if (picture.selection) return PICTURE::box(*picture.selection);
  if (boxes.size() == 1) return window(picture.size);
  Window all;
  for (const Box &box : boxes) all = joined(all, box.window);
  return all;
}
