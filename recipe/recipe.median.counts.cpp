// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.median.internal.hpp"

namespace {
using namespace PHOTO;
using RECIPE::MEDIAN::Byte;
using RECIPE::MEDIAN::Bytes;
using Tally = std::uint16_t;
using Bins [[gnu::vector_size(32)]] = Tally;

struct Counts {
  Bins coarse{};
  std::array<Bins, 16> fine{};
  Tally count = 0;
};

struct Sliding {
  Counts counts;
  std::array<Whole, 16> fresh;
};

struct Row {
  const Vector<Counts> &columns;
  Whole span = 1;
};

void turn(
  Vector<Counts> &columns, const Bytes &from, Whole channel, Whole row,
  Flag in) {
  const Byte *values = &from.planes[channel][row * from.wide];
  const Byte *counted = &from.counted[row * from.wide];
  for (Whole x = 0; x < from.wide; ++x) {
    const Tally one = in ? counted[x] : Tally(-counted[x]);
    Counts &column = columns[x];
    const Whole bin = values[x] >> 4, slot = values[x] & 15;
    column.coarse[bin] += one;
    column.fine[bin][slot] += one;
    column.count += one;
  }
}

void freshen(Sliding &now, const Row &row, Whole bin, Whole x) {
  Bins &fine = now.counts.fine[bin];
  Whole &from = now.fresh[bin];
  if (from == NONE || 2 * (x - from) >= row.span) {
    fine = Bins{};
    for (Whole at = x; at < x + row.span; ++at)
      fine += row.columns[at].fine[bin];
  } else {
    for (Whole at = from; at < x; ++at)
      fine += row.columns[at + row.span].fine[bin] - row.columns[at].fine[bin];
  }
  from = x;
}

auto sought(Sliding &now, const Row &row, Whole x) -> Byte {
  if (now.counts.count == 0) return 0;
  Whole left = (now.counts.count + 1u) / 2, bin = 0, slot = 0;
  while (now.counts.coarse[bin] < left) left -= now.counts.coarse[bin++];
  ::freshen(now, row, bin, x);
  const Bins &fine = now.counts.fine[bin];
  while (fine[slot] < left) left -= fine[slot++];
  return Byte(bin * 16 + slot);
}

void slide(const Row &row, Whole wide, Byte *to) {
  Sliding now;
  now.fresh.fill(NONE);
  const auto add = [&](const Counts &column) {
    now.counts.coarse += column.coarse;
    now.counts.count += column.count;
  };
  for (Whole x = 0; x + 1 < row.span; ++x) add(row.columns[x]);
  for (Whole x = 0; x < wide; ++x) {
    add(row.columns[x + row.span - 1]);
    to[x] = ::sought(now, row, x);
    now.counts.coarse -= row.columns[x].coarse;
    now.counts.count -= row.columns[x].count;
  }
}

}  // namespace

void PHOTO::RECIPE::MEDIAN::counted(
  const Bytes &from, Whole channel, Whole radius, Byte *to) {
  const Whole halo = 2 * radius, wide = from.wide - halo;
  Vector<Counts> columns(from.wide);
  for (Whole y = 0; y < halo; ++y) ::turn(columns, from, channel, y, true);
  for (Whole y = 0; y + halo < from.deep; ++y) {
    ::turn(columns, from, channel, y + halo, true);
    ::slide({columns, halo + 1}, wide, to + y * wide);
    ::turn(columns, from, channel, y, false);
  }
}
