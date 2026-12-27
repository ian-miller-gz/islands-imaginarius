// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "session.place.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto side(Whole side, double scale, Whole most) -> Whole {
  const auto wanted = Whole(std::llround(double(side) * scale));
  return std::clamp<Whole>(wanted, 1, most);
}

auto along(Whole image, Whole canvas, Integer middle) -> Integer {
  const Integer room = Integer(canvas) - Integer(image);
  return std::clamp<Integer>(middle - Integer(image / 2), 0, room);
}

}  // namespace

auto PHOTO::SESSION::PLACE::fitted(Size image, Size canvas) -> Size {
  if (image.w <= canvas.w && image.h <= canvas.h) return image;
  const double across = double(canvas.w) / double(image.w);
  const double down = double(canvas.h) / double(image.h);
  const double scale = std::min(across, down);
  return {::side(image.w, scale, canvas.w), ::side(image.h, scale, canvas.h)};
}

auto PHOTO::SESSION::PLACE::corner(Size image, Size canvas, Cell middle)
  -> Cell {
  return {
    ::along(image.w, canvas.w, middle.x), ::along(image.h, canvas.h, middle.y)};
}

auto PHOTO::SESSION::PLACE::edited(
  const Picture &picture, const Vector<Image> &images) -> Edit {
  Picture after = picture;
  for (const auto &[name, tiles] : images) {
    Layer layer = STACK::blank(after);
    const String typed = PALETTE::NAMES::clean(name);
    if (!typed.empty()) layer.facts.name = STACK::named(after, typed);
    layer.tiles = tiles;
    after = STACK::added(after, layer).after;
  }
  return edit(STACKED, picture, std::move(after), ACT);
}
