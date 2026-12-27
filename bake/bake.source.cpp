// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "bake.source.hpp"

#include <algorithm>
#include <cstdint>

#include "../cartridge.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::Lane;
using RECIPE::Lanes;

using Sum [[gnu::vector_size(16)]] = std::uint32_t;
using Sums = std::array<Sum, SIDE * SIDE>;

auto weighed(const Colour &one) -> Sum {
  const std::uint32_t alpha = one.alpha;
  return Sum{one.red, one.green, one.blue, 1} * alpha;
}

void add(const Pixels &pixels, Size from, Whole coarser, Sums &sums) {
  const Whole run = std::min(Whole{1} << coarser, SIDE);
  for (Whole y = 0; y < SIDE; ++y) {
    const Colour *one = pixels.data() + y * SIDE;
    Sum *to = sums.data() + ((from.h + y) >> coarser) * SIDE;
    for (Whole x = 0; x < SIDE; x += run) {
      Sum sum = {};
      for (Whole at = 0; at < run; ++at) sum += ::weighed(*one++);
      to[(from.w + x) >> coarser] += sum;
    }
  }
}

auto mean(const Sum &sum, Whole count) -> Lane {
  constexpr Float FULL = PALETTE::WHOLE;
  const Float part = 1.0f / Float(count), colour = part / (FULL * FULL);
  return __builtin_convertvector(sum, Lane) *
         Lane{colour, colour, colour, part / FULL};
}

auto summed(const Picture &picture, Size from, Whole coarser) -> Sums {
  const Whole wide = across(picture.size), deep = tiles(picture.size) / wide;
  const Whole side = Whole{1} << coarser;
  Sums sums{};
  for (Whole y = from.h; y < std::min(from.h + side, deep); ++y)
    for (Whole x = from.w; x < std::min(from.w + side, wide); ++x)
      if (const Tile tile = target(picture, y * wide + x))
        ::add(
          *tile, {(x - from.w) * SIDE, (y - from.h) * SIDE}, coarser, sums);
  return sums;
}

void fetched(const Picture &picture, Whole coarser, Whole tile, Lanes &to) {
  const Size size = picture.size;
  const Cell corner = PICTURE::corner(COMPOSITE::halved(size, coarser), tile);
  const Whole x = Whole(corner.x) << coarser, y = Whole(corner.y) << coarser;
  const Whole side = Whole{1} << coarser;
  const Sums sums = ::summed(picture, {x / SIDE, y / SIDE}, coarser);
  const auto room = [side](Whole from, Whole whole) {
    return from < whole ? std::min(side, whole - from) : 0;
  };
  for (Whole at = 0; at < to.size(); ++at) {
    const Whole count = room(x + at % SIDE * side, size.w) *
                        room(y + at / SIDE * side, size.h);
    to[at] = count == 0 ? Lane{} : ::mean(sums[at], count);
  }
}

}  // namespace

auto PHOTO::BAKE::reader(const Picture &picture, const RECIPE::Place &place)
  -> RECIPE::Reader {
  RECIPE::Reader made;
  made.place = place;
  made.fetch = [&picture](Whole coarser, Whole tile, Lanes &to) {
    ::fetched(picture, coarser, tile, to);
  };
  return made;
}
