// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>

#include "tools.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::WAND::BINS;
using TOOLS::WAND::Colours;

constexpr Whole FINE = 4;
constexpr Channel HALF = 128;

auto line(Colour one) -> Whole {
  return one.red / FINE * BINS + one.green / FINE;
}

auto bit(Colour one) -> Row { return Row{1} << one.blue / FINE; }

void add(Colours &colours, Colour one) {
  if (!colours.any) colours.first = one;
  colours.any = true;
  colours.one = colours.one && one == colours.first;
  if (one.alpha < HALF)
    colours.clear = true;
  else
    colours.bins[::line(one)] |= ::bit(one);
}

void reached(Vector<Row> &bins, Whole step) {
  const Vector<Row> before = bins;
  for (Whole at = 0; at < bins.size(); ++at) {
    const Whole place = at / step % BINS;
    if (place > 0) bins[at] |= before[at - step];
    if (place + 1 < BINS) bins[at] |= before[at + step];
  }
}

}  // namespace

void PHOTO::TOOLS::WAND::add(
  Colours &colours, const Tile &tile, const Rows &rows) {
  static const Pixels CLEAR{};
  const Pixels &pixels = tile ? *tile : CLEAR;
  for (Whole y = 0; y < SIDE; ++y)
    for (Row left = rows[y]; left != 0; left &= left - 1)
      ::add(colours, pixels[y * SIDE + Whole(std::countr_zero(left))]);
}

void PHOTO::TOOLS::WAND::add(Colours &colours, const Colours &other) {
  if (!other.any) return;
  if (!colours.any) return void(colours = other);
  colours.one = colours.one && other.one && colours.first == other.first;
  colours.clear = colours.clear || other.clear;
  for (Whole at = 0; at < colours.bins.size(); ++at)
    colours.bins[at] |= other.bins[at];
}

void PHOTO::TOOLS::WAND::widen(Colours &colours, Whole by) {
  for (Whole one = 0; one < by; ++one) {
    for (Row &row : colours.bins) row |= row << 1 | row >> 1;
    ::reached(colours.bins, 1);
    ::reached(colours.bins, BINS);
  }
}

auto PHOTO::TOOLS::WAND::matches(const Colours &colours, const Tile &tile)
  -> Rows {
  if (!tile) return colours.clear ? FULL : Rows{};
  Rows rows{};
  for (Whole at = 0; at < tile->size(); ++at) {
    const Colour one = (*tile)[at];
    const Flag like = one.alpha < HALF
                        ? colours.clear
                        : (colours.bins[::line(one)] & ::bit(one)) != 0;
    rows[at / SIDE] |= Row(like) << at % SIDE;
  }
  return rows;
}
