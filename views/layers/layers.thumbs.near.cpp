// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../composite.hpp"
#include "../views.bounds.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;
using PICTURE::Window;
namespace THUMB = COMPOSITE::THUMB;

constexpr Whole TWICE = 2;

auto extent(const Window &window) -> PICTURE::Size {
  return {
    Whole(window.to.x - window.from.x), Whole(window.to.y - window.from.y)};
}

auto level(const Slot &slot) -> Whole {
  const PICTURE::Size part = ::extent(slot.part);
  Whole level = slot.tried == nullptr ? coarse(slot.size) : 0;
  while (level > 0 &&
         std::max(part.w, part.h) >> level < store().side * ::TWICE)
    --level;
  return level;
}

auto halved(const Window &window, Whole level, PICTURE::Size size) -> Window {
  const Integer up = (Integer(1) << level) - 1;
  return {
    {window.from.x >> level, window.from.y >> level},
    {std::min<Integer>((window.to.x + up) >> level, size.w),
     std::min<Integer>((window.to.y + up) >> level, size.h)}};
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::THUMBS::part(
  const PICTURE::Layer &layer, PICTURE::Face face) -> Window {
  const PICTURE::Size size = layer.tiles.size;
  if (face != PICTURE::BODY || !layer.tiles.table || plain(layer, face))
    return PICTURE::window(size);
  return THUMB::seen(size, BOUNDS::drawn(layer), store().side);
}

auto PHOTO::VIEWS::LAYERS::THUMBS::close(const Slot &slot) -> Flag {
  return ::extent(slot.part) != slot.size;
}

auto PHOTO::VIEWS::LAYERS::THUMBS::near(Slot &slot, const PICTURE::Layer &layer)
  -> Whole {
  const Whole level = ::level(slot);
  const PICTURE::Picture *half =
    level == 0 ? nullptr : LAYERS::THUMBS::halved(slot, level);
  if (level > 0 && half == nullptr) return 0;
  const PICTURE::Layer &from =
    level == 0 ? layer : PICTURE::layer(*half, slot.layer);
  const Window seen = ::halved(slot.part, level, from.tiles.size);
  THUMB::lay(
    from, seen, THUMB::fit(slot.size, store().side), slot.cell, store().side);
  slot.written = false;
  slot.owed.clear();
  return PICTURE::tiles(::extent(seen));
}
