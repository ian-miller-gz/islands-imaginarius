// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/input.hpp>

#include "brush.sizing.hpp"

namespace {
using namespace PHOTO;
using VIEWPORT::Point;

std::optional<Point> fed;
Flag begun = false;

}  // namespace

auto PHOTO::VIEWS::SIZING::hand() -> Hand {
  if (::fed) return {true, std::exchange(::begun, true) ? *::fed : Point{}};
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  return {pointer.right, {pointer.x, pointer.y}};
}

void PHOTO::VIEWS::SIZING::feed(const std::optional<Point> &by) {
  if (!::fed) ::begun = false;
  ::fed = by;
}
