// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.fine.hpp"

#include <cstring>
#include <numeric>

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL::RICE;
using PICTURE::Channel, PICTURE::SIDE;

constexpr Whole MEAN = 48;
constexpr Whole HALF = 32;
constexpr Whole ONES = (Whole{1} << LONG) - 1;

struct Bits {
  Byte *to = nullptr;
  Whole held = 0, count = 0;
};

auto put(Bits bits, Whole value, Whole count) -> Bits {
  bits.held |= value << bits.count;
  bits.count += count;
  if (bits.count < HALF) return bits;
  std::memcpy(bits.to, &bits.held, HALF / BYTE);
  return {bits.to + HALF / BYTE, bits.held >> HALF, bits.count - HALF};
}

auto coded(Bits bits, Row row) -> Bits {
  for (Channel &one : row) one = folded(one);
  const Whole sum = std::accumulate(row.begin(), row.end(), Whole{0});
  if (sum == 0) return ::put(bits, EVEN, STATED);
  Whole low = 0;
  while (low < STEEP && (sum >> (low + 1)) >= ::MEAN) ++low;
  bits = ::put(bits, low, STATED);
  const Whole rest = (Whole{1} << low) - 1;
  for (const Whole one : row) {
    const Whole ones = one >> low;
    if (ones >= LONG)
      bits = ::put(bits, ::ONES | one << LONG, LONG + DEPTH);
    else
      bits = ::put(
        bits, ((Whole{1} << ones) - 1) | (one & rest) << (ones + 1),
        ones + 1 + low);
  }
  return bits;
}

auto differed(const Plane &plane, Whole y) -> Row {
  Row row;
  const Channel *above = plane.data() + y * WIDE, *own = above + WIDE;
  for (Whole x = 0; x < SIDE; ++x)
    row[x] = Channel(own[x + 1] - foretold(own[x], above[x + 1], above[x]));
  return row;
}

void lessened(Row &row, const Row &green) {
  for (Whole x = 0; x < SIDE; ++x) row[x] = Channel(row[x] - green[x]);
}

template <Whole DEEP>
auto packed(const Channel *values) -> JOURNAL::Bytes {
  JOURNAL::Bytes bytes(DEEP * SIDE * ROW / BYTE + sizeof(Whole));
  Bits bits{bytes.data()};
  std::array<Plane, DEEP> planes{};
  for (Whole at = 0; at < JOURNAL::PLACES; ++at)
    for (Whole one = 0; one < DEEP; ++one)
      planes[one][placed(at)] = values[at * DEEP + one];
  std::array<Row, DEEP> rows;
  for (Whole y = 0; y < SIDE; ++y) {
    for (Whole one = 0; one < DEEP; ++one)
      rows[one] = ::differed(planes[one], y);
    if constexpr (DEEP > 1) {
      ::lessened(rows[0], rows[GREEN]);
      ::lessened(rows[2], rows[GREEN]);
    }
    for (const Row &row : rows) bits = ::coded(bits, row);
  }
  std::memcpy(bits.to, &bits.held, sizeof(Whole));
  const Whole count = Whole(bits.to - bytes.data());
  bytes.resize(count + (bits.count + BYTE - 1) / BYTE);
  return bytes;
}

}  // namespace

auto PHOTO::JOURNAL::fine(const PICTURE::Pixels &pixels) -> Bytes {
  return ::packed<DEEP>(&pixels.front().red);
}

auto PHOTO::JOURNAL::fine(const PICTURE::Cells &cells) -> Bytes {
  return ::packed<1>(cells.data());
}
