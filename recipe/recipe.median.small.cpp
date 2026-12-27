// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cstring>

#include "recipe.median.internal.hpp"

namespace {
using namespace PHOTO;
using RECIPE::MEDIAN::Byte;
using RECIPE::MEDIAN::ROOM;
using Many [[gnu::vector_size(ROOM)]] = Byte;

struct Pair {
  Whole low = 0, high = 0;
};

constexpr std::array<Pair, 19> SMITH = {
  {{1, 2},
   {4, 5},
   {7, 8},
   {0, 1},
   {3, 4},
   {6, 7},
   {1, 2},
   {4, 5},
   {7, 8},
   {0, 3},
   {5, 8},
   {4, 7},
   {3, 6},
   {1, 4},
   {2, 5},
   {4, 7},
   {4, 2},
   {6, 4},
   {4, 2}}};

auto middle(std::array<Many, 9> &nine) -> const Many & {
  for (const auto &[low, high] : SMITH) {
    const Many one = nine[low], other = nine[high];
    nine[low] = one < other ? one : other;
    nine[high] = one < other ? other : one;
  }
  return nine[4];
}

}  // namespace

void PHOTO::RECIPE::MEDIAN::sorted(const Bytes &from, Whole channel, Byte *to) {
  const Whole wide = from.wide - 2;
  for (Whole y = 0; y + 2 < from.deep; ++y)
    for (Whole x = 0; x < wide; x += ROOM) {
      const Byte *corner = &from.planes[channel][y * from.wide + x];
      std::array<Many, 9> nine;
      for (Whole at = 0; at < nine.size(); ++at)
        std::memcpy(&nine[at], corner + at / 3 * from.wide + at % 3, ROOM);
      std::memcpy(to + y * wide + x, &::middle(nine), ROOM);
    }
}
