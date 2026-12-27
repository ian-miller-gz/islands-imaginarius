// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.bounds.hpp"

#include <algorithm>
#include <memory>

#include "../work.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Window;

struct Kept {
  std::weak_ptr<const void> tiles, mask;
  Flag masked = false;
  Window box;
};
Vector<Kept> kept;

auto lives(const Kept &one, const PICTURE::Layer &layer) -> Flag {
  return one.tiles.lock() == layer.tiles.table &&
         one.masked == (layer.mask != nullptr) &&
         one.mask.lock() == layer.mask;
}

void swept() {
  std::erase_if(
    ::kept, [](const Kept &one) { return one.tiles.expired(); });
}

}  // namespace

auto PHOTO::VIEWS::BOUNDS::box(const PICTURE::Layer &layer) -> Window {
  if (!layer.tiles.table) return {};
  if (!layer.facts.masked && layer.mask) return drawn(layer);
  const auto at = std::ranges::find_if(
    ::kept, [&](const Kept &one) { return ::lives(one, layer); });
  if (at != ::kept.end()) return at->box;
  ::swept();
  const Window made = PHOTO::ALIGN::box(layer, WORK::CREW::share(0.0f));
  ::kept.push_back(
    {layer.tiles.table, layer.mask, layer.mask != nullptr, made});
  return made;
}

auto PHOTO::VIEWS::BOUNDS::drawn(const PICTURE::Layer &layer) -> Window {
  PICTURE::Layer bare = layer;
  bare.mask = nullptr;
  return box(bare);
}

auto PHOTO::VIEWS::BOUNDS::picked(const PICTURE::Picture &picture)
  -> Vector<PHOTO::ALIGN::Box> {
  return PHOTO::ALIGN::boxes(
    picture, PICTURE::TREE::chosen(picture), BOUNDS::box);
}
