// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <array>
#include <cstdlib>

#include "picture.search.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

struct Sought {
  int red = 0, green = 0, blue = 0, alpha = 0;
  int most = 0, near = 0;
};

auto matched(const Colour *line, const Sought &one) -> Row {
  std::array<int, SIDE> far;
  for (Whole x = 0; x < SIDE; ++x) {
    const int alpha = line[x].alpha;
    const int red = std::abs(line[x].red * alpha - one.red);
    const int green = std::abs(line[x].green * alpha - one.green);
    const int blue = std::abs(line[x].blue * alpha - one.blue);
    far[x] = int(std::max(std::max(red, green), blue) > one.most) |
             int(std::abs(alpha - one.alpha) > one.near);
  }
  Row row = 0;
  for (Whole x = 0; x < SIDE; ++x) row |= Row(far[x] == 0) << x;
  return row;
}

}  // namespace

auto PHOTO::PICTURE::SEARCH::matches(
  const Tile &tile, Colour pressed, Whole tolerance) -> Rows {
  const int alpha = pressed.alpha, near = int(tolerance);
  const Sought one{pressed.red * alpha,   pressed.green * alpha,
                   pressed.blue * alpha,  alpha,
                   near * PALETTE::WHOLE, near};
  static const std::array<Colour, SIDE> CLEAR{};
  if (!tile) return ::matched(CLEAR.data(), one) != 0 ? FULL : Rows{};
  Rows rows{};
  for (Whole y = 0; y < SIDE; ++y)
    rows[y] = ::matched(tile->data() + y * SIDE, one);
  return rows;
}
