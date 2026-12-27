// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string_view>
#include <tuple>

#include "views.surface.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Look;
using SURFACE::Over;

auto overs() -> Vector<Over> & {
  static Vector<Over> rows;
  return rows;
}

auto before(const Over &one, const Over &other) -> Flag {
  return std::tuple(one.rank, std::string_view(one.name)) <
         std::tuple(other.rank, std::string_view(other.name));
}

struct Box {
  Float west, north, east, south;
};

auto bounded(const Look &look) -> Box {
  const auto &[x, y, w, h] = look.crop;
  const auto &[across, down, east, south] = look.lie;
  Box box{INFINITY, INFINITY, -INFINITY, -INFINITY};
  for (Whole one = 0; one < 4; ++one) {
    const Float over = x - look.left + (one % 2 == 0 ? 0.0f : w);
    const Float under = y - look.top + (one / 2 == 0 ? 0.0f : h);
    const Float a = across * over - down * under + east;
    const Float b = down * over + across * under + south;
    box = {
      std::min(box.west, a), std::min(box.north, b), std::max(box.east, a),
      std::max(box.south, b)};
  }
  return box;
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::offer(const Over &over) -> Flag {
  Vector<Over> &rows = ::overs();
  rows.insert(std::ranges::upper_bound(rows, over, ::before), over);
  return true;
}

auto PHOTO::VIEWS::SURFACE::viewed(
  const Look &look, PICTURE::Size size, Whole level, Integer more)
  -> Vector<Whole> {
  const auto &[west, north, east, south] = ::bounded(look);
  const Float scale = look.scale * Float(Whole{1} << level);
  const auto low = [&](Float at) {
    return Integer(std::floor(at / scale)) - more;
  };
  const auto high = [&](Float at) {
    return Integer(std::ceil(at / scale)) + more;
  };
  return PICTURE::met(
    size, {{low(west), low(north)}, {high(east), high(south)}});
}

void PHOTO::VIEWS::SURFACE::lay(
  Whole region, const Look &look, GFX::Pass &pass) {
  const PICTURE::Size size = GET::shown(look.document).size;
  if (size.w == 0 || look.crop.w <= 0.0f || look.crop.h <= 0.0f) return;
  const Purse purse;
  if (const Screen *screen = sourced(region, look))
    draw(*screen, size, look, pass);
  if (look.bare) return;
  for (const Over &over : ::overs()) over.lay(region, look, pass);
}
