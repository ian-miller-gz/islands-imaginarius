// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.frame.hpp"

#include <algorithm>
#include <utility>

namespace {

using namespace PHOTO;
using namespace PHOTO::PICTURE;
using FRAME::FAR;

constexpr Wide LONG = FRAME::MOST;

struct Span {
  Wide from = 0, to = 1;
};

auto pulled(Span span, Wide side, Wide by) -> Span {
  if (side > 0)
    span.to = std::clamp(span.to + by, span.from + 1, span.from + ::LONG);
  else if (side < 0)
    span.from = std::clamp(
      span.from + by, std::max(span.to - ::LONG, -::FAR),
      std::min(span.to - 1, ::FAR));
  return span;
}

auto carried(Wide from, Wide by) -> Wide {
  return std::clamp(from + by, -::FAR, ::FAR);
}

auto drawn(Wide from, Wide to) -> Span {
  const Wide held = std::clamp(from, -::FAR, ::FAR);
  if (to >= held) return {held, std::clamp(to, held + 1, held + ::LONG)};
  return {std::clamp(to, std::max(held - ::LONG, -::FAR), held), held};
}

auto framed(Span across, Span down) -> FRAME::Frame {
  return {
    across.from, down.from, Whole(across.to - across.from),
    Whole(down.to - down.from)};
}

}  // namespace

auto PHOTO::PICTURE::FRAME::whole(const Picture &picture) -> Frame {
  return {0, 0, picture.size.w, picture.size.h};
}

auto PHOTO::PICTURE::FRAME::framed(const Window &box) -> Frame {
  return ::framed(
    {box.from.x, std::max(box.to.x, box.from.x + 1)},
    {box.from.y, std::max(box.to.y, box.from.y + 1)});
}

auto PHOTO::PICTURE::FRAME::pulled(const Frame &from, Side side, Wide x, Wide y)
  -> Frame {
  if (side == Side{})
    return {::carried(from.x, x), ::carried(from.y, y), from.w, from.h};
  return ::framed(
    ::pulled({from.x, from.x + Wide(from.w)}, side.across, x),
    ::pulled({from.y, from.y + Wide(from.h)}, side.down, y));
}

auto PHOTO::PICTURE::FRAME::drawn(Cell from, Cell to) -> Frame {
  return ::framed(::drawn(from.x, to.x), ::drawn(from.y, to.y));
}
