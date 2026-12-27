// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>

#include "journal.tile.hpp"

namespace PHOTO::JOURNAL {

auto fine(const PICTURE::Pixels &pixels) -> Bytes;

auto fine(const PICTURE::Cells &cells) -> Bytes;

void fine(BYTES::Body &body, PICTURE::Pixels &pixels);

void fine(BYTES::Body &body, PICTURE::Cells &cells);

namespace RICE {

constexpr Whole WIDE = PICTURE::SIDE + 1;
constexpr Whole EVEN = 15;
constexpr Whole STATED = 4;
constexpr Whole GREEN = 1;
constexpr Whole STEEP = 7;
constexpr Whole LONG = 24;
constexpr Whole DEPTH = 8;
constexpr Whole BYTE = 8;
constexpr Whole ROW = STATED + PICTURE::SIDE * (LONG + DEPTH);

using Plane = std::array<PICTURE::Channel, WIDE * WIDE>;
using Short = std::int16_t;
using Row = std::array<PICTURE::Channel, PICTURE::SIDE>;

constexpr auto placed(Whole at) -> Whole {
  return (at / PICTURE::SIDE + 1) * WIDE + at % PICTURE::SIDE + 1;
}

constexpr auto folded(PICTURE::Channel one) -> PICTURE::Channel {
  return PICTURE::Channel(one << 1 ^ -(one >> 7));
}
constexpr auto unfolded(PICTURE::Channel one) -> PICTURE::Channel {
  return PICTURE::Channel(one >> 1 ^ -(one & 1));
}

constexpr auto foretold(Short left, Short above, Short corner) -> Short {
  const Short sum = Short(left + above - corner);
  const Short most = left < above ? above : left;
  const Short least = left < above ? left : above;
  const Short under = sum < most ? sum : most;
  return under < least ? least : under;
}

}  // namespace RICE

}  // namespace PHOTO::JOURNAL
