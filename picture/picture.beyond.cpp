// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.beyond.internal.hpp"
#include "picture.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer STEP = SIDE;

auto empty(const Window &window) -> Flag {
  return window.to.x <= window.from.x || window.to.y <= window.from.y;
}

auto tiled(const Window &window, Integer far, Size size) -> Window {
  const auto down = [](Integer value) {
    return floored(value, ::STEP) * ::STEP;
  };
  const auto from = [&](Integer value) {
    return std::clamp<Integer>(down(value), down(-far), 0);
  };
  const auto to = [&](Integer value, Whole side) {
    const Integer all = -down(-Integer(side));
    return std::clamp<Integer>(-down(-value), all, all - down(-far));
  };
  return {
    {from(window.from.x), from(window.from.y)},
    {to(window.to.x, size.w), to(window.to.y, size.h)}};
}

}  // namespace

auto PHOTO::PICTURE::BEYOND::sized(const Window &window) -> Size {
  return {
    Whole(window.to.x - window.from.x), Whole(window.to.y - window.from.y)};
}

auto PHOTO::PICTURE::BEYOND::window(const Layer &layer) -> Window {
  if (!layer.beyond) return PICTURE::window(layer.tiles.size);
  const auto &[from, tiles, mask] = *layer.beyond;
  const auto &[w, h] = tiles.size;
  return {from, {from.x + Integer(w), from.y + Integer(h)}};
}

auto PHOTO::PICTURE::BEYOND::joined(const Window &one, const Window &other)
  -> Window {
  if (::empty(one)) return other;
  if (::empty(other)) return one;
  return {
    {std::min(one.from.x, other.from.x), std::min(one.from.y, other.from.y)},
    {std::max(one.to.x, other.to.x), std::max(one.to.y, other.to.y)}};
}

auto PHOTO::PICTURE::BEYOND::room(const Window &wanted, Size size) -> Window {
  const Window all = joined(wanted, PICTURE::window(size));
  if (all.from == Cell{} && sized(all) == size) return all;
  Integer far = MOST;
  Window made = ::tiled(all, far, size);
  while (far > 0 && !fits(sized(made)))
    made = ::tiled(all, far = far * 7 / 8, size);
  return far > 0 ? made : PICTURE::window(size);
}
