// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "resample.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

struct Span {
  Wide west = 0;
  Whole before = 0, count = 0;
};

auto spanned(const PICTURE::Window &window, const PICTURE::Window &held)
  -> Span {
  const Wide wide = window.to.x - window.from.x;
  const Wide west = std::clamp(window.from.x, held.from.x, held.to.x - 1);
  const Wide east = std::clamp(window.to.x, west + 1, held.to.x);
  const Wide before = std::clamp<Wide>(west - window.from.x, 0, wide - 1);
  return {west, Whole(before), Whole(std::min(east - west, wide - before))};
}

template <class Plane>
auto line(const Plane &from, Wide y, const Span &span, Whole wide, Dot *to)
  -> Flag {
  const Whole past = span.before + span.count;
  const Flag drawn =
    row(from, y, span.west, span.west + Wide(span.count), to + span.before);
  std::fill_n(to, span.before, to[span.before]);
  std::fill_n(to + past, wide - past, to[past - 1]);
  return drawn;
}

template <class Plane>
auto filled(
  Block &block, const Plane &from, const PICTURE::Window &window,
  const PICTURE::Window &held) -> Flag {
  block.window = window;
  block.wide = Whole(window.to.x - window.from.x);
  block.dots.resize(block.wide * Whole(window.to.y - window.from.y));
  const Span span = ::spanned(window, held);
  Flag drawn = false;
  Wide last = -1;
  for (Wide y = window.from.y; y < window.to.y; ++y) {
    Dot *to = block.dots.data() + Whole(y - window.from.y) * block.wide;
    const Wide near = std::clamp(y, held.from.y, held.to.y - 1);
    if (near == last)
      std::copy_n(to - block.wide, block.wide, to);
    else if (::line(from, near, span, block.wide, to))
      drawn = true;
    last = near;
  }
  return drawn;
}

}  // namespace

auto PHOTO::RESAMPLE::gather(
  Block &block, const PICTURE::Tiles &from, const PICTURE::Window &window,
  const PICTURE::Window &held) -> Flag {
  return ::filled(block, from, window, held);
}

auto PHOTO::RESAMPLE::gather(
  Block &block, const PICTURE::Cover &from, const PICTURE::Window &window,
  const PICTURE::Window &held) -> Flag {
  return ::filled(block, from, window, held);
}
