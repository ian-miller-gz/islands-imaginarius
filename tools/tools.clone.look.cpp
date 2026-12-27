// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.clone.look.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::CLONE::From;
using TOOLS::CLONE::Look;

constexpr Whole BYTES = 4, FINEST = 4, FINE = 2;
constexpr Whole LARGE = 160;

struct Held {
  const From &from;
  Whole place = NONE;
  Tile tile;

  auto at(Integer x, Integer y) -> Colour {
    const Cell cell = {x + from.by.x, y + from.by.y};
    const Whole now = seat(from.size, cell);
    if (now == NONE) return {};
    if (now != place) tile = from.reader(place = now);
    if (!tile) return {};
    return (*tile)[Whole(cell.y) % SIDE * SIDE + Whole(cell.x) % SIDE];
  }
};

auto samples(const Look &look) -> Whole {
  const Whole most = look.side > ::LARGE ? ::FINE : ::FINEST;
  const Float shrunk = std::ceil(look.wide / Float(look.side) - 0.01f);
  return std::clamp(Whole(std::max(shrunk, 1.0f)), Whole{1}, most);
}

struct Sum {
  Whole red = 0, green = 0, blue = 0, alpha = 0;

  void add(const Colour &one) {
    red += one.red * one.alpha;
    green += one.green * one.alpha;
    blue += one.blue * one.alpha;
    alpha += one.alpha;
  }
};

void written(Byte *to, const Sum &sum, Whole count, Channel tip) {
  if (sum.alpha == 0) return;
  const Whole half = sum.alpha / 2;
  to[0] = Byte((sum.red + half) / sum.alpha);
  to[1] = Byte((sum.green + half) / sum.alpha);
  to[2] = Byte((sum.blue + half) / sum.alpha);
  to[3] = Byte(sum.alpha * tip / count / PALETTE::WHOLE);
}

}  // namespace

auto PHOTO::TOOLS::CLONE::needed(const From &from, const Look &look)
  -> Vector<Whole> {
  const Float half = look.wide / 2;
  const Cell low = VIEWPORT::cell({look.at.x - half, look.at.y - half});
  const Cell high = VIEWPORT::cell({look.at.x + half, look.at.y + half});
  return met(
    from.size, {{low.x + from.by.x, low.y + from.by.y},
                {high.x + from.by.x + 1, high.y + from.by.y + 1}});
}

auto PHOTO::TOOLS::CLONE::looked(
  const From &from, const Look &look, const Vector<Channel> &tip)
  -> Vector<Byte> {
  const Whole side = look.side, fine = ::samples(look);
  const Float unit = look.wide / Float(side), step = unit / Float(fine);
  const Float west = look.at.x - look.wide / 2 + step / 2;
  const Float north = look.at.y - look.wide / 2 + step / 2;
  Vector<Byte> made(side * side * ::BYTES);
  ::Held held{from, NONE, nullptr};
  const auto cell = [](Float at) { return Integer(std::floor(at)); };
  for (Whole at = 0; at < side * side; ++at) {
    if (tip[at] == 0) continue;
    const Float x = west + Float(at % side) * unit;
    const Float y = north + Float(at / side) * unit;
    ::Sum sum;
    for (Whole each = 0; each < fine * fine; ++each)
      sum.add(held.at(
        cell(x + Float(each % fine) * step),
        cell(y + Float(each / fine) * step)));
    ::written(made.data() + at * ::BYTES, sum, fine * fine, tip[at]);
  }
  return made;
}
