// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.tree.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot FIRST = "Layer 1";

auto held(Whole side) -> Whole {
  return std::clamp<Whole>(side, 1, PICTURE::MOST);
}

}  // namespace

auto PHOTO::PICTURE::create(Size size) -> Picture {
  Picture picture;
  picture.size = {::held(size.w), ::held(size.h)};
  picture.layers.push_back(
    {.number = picture.aimed,
     .facts = {.name = ::FIRST},
     .tiles = {picture.size, nullptr}});
  return picture;
}

auto PHOTO::PICTURE::place(const Picture &picture, Whole layer) -> Whole {
  const auto &layers = picture.layers;
  const auto found = std::ranges::find(layers, layer, &Layer::number);
  return found == layers.end() ? NONE : Whole(found - layers.begin());
}

auto PHOTO::PICTURE::layer(const Picture &picture, Whole layer)
  -> const Layer & {
  Whole found = place(picture, layer);
  if (found == NONE) found = place(picture, picture.aimed);
  return found == NONE ? picture.layers.back() : picture.layers[found];
}

auto PHOTO::PICTURE::barred(const Picture &picture, Whole layer) -> Bar {
  const Layer &held = PICTURE::layer(picture, layer);
  if (picture.face == QUICK) return {};
  const Flag body = picture.face == BODY;
  const Bar bar = {
    held.number, !TREE::shown(picture, held),
    held.facts.locked || (body && held.facts.paint),
    body && held.form != PIXEL};
  return bar.hidden || bar.locked || bar.made ? bar : Bar{};
}
