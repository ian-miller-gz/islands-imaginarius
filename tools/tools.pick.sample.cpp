// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.pick.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

struct Sum {
  Whole red = 0, green = 0, blue = 0, alpha = 0;
};

void add(Sum &sum, Colour one) {
  sum.red += Whole(one.red) * one.alpha;
  sum.green += Whole(one.green) * one.alpha;
  sum.blue += Whole(one.blue) * one.alpha;
  sum.alpha += one.alpha;
}

void summed(Sum &sum, const Tile &tile, Cell corner, const Window &part) {
  if (!tile) return;
  const Integer side = Integer(SIDE);
  const auto held = [&](Integer at) { return std::clamp(at, 0l, side); };
  const Integer left = held(part.from.x - corner.x);
  const Integer right = held(part.to.x - corner.x);
  const Integer end = held(part.to.y - corner.y);
  for (Integer y = held(part.from.y - corner.y); y < end; ++y)
    for (Integer x = left; x < right; ++x)
      ::add(sum, (*tile)[Whole(y * side + x)]);
}

}  // namespace

auto PHOTO::TOOLS::PICK::sampled(
  const SEARCH::Reader &read, Size size, Cell at, Whole side)
  -> std::optional<Colour> {
  if (seat(size, at) == NONE) return std::nullopt;
  const Integer half = Integer(side / 2);
  const Window square{
    {std::max(at.x - half, 0l), std::max(at.y - half, 0l)},
    {std::min(at.x + half + 1, Integer(size.w)),
     std::min(at.y + half + 1, Integer(size.h))}};
  Sum sum;
  for (const Whole tile : met(size, square))
    ::summed(sum, read(tile), corner(size, tile), square);
  if (sum.alpha == 0) return std::nullopt;
  const auto mean = [&](Whole of) {
    return Channel((of + sum.alpha / 2) / sum.alpha);
  };
  return Colour{
    mean(sum.red), mean(sum.green), mean(sum.blue), PALETTE::WHOLE};
}
