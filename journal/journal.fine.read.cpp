// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <cstring>

#include "journal.fine.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL::RICE;
using JOURNAL::BYTES::Body;
using PICTURE::Channel, PICTURE::SIDE;

struct Bits {
  const Byte *bytes = nullptr;
  Whole at = 0;
  Flag good = true;
};

auto ahead(const Bits &bits) -> Whole {
  Whole held = 0;
  std::memcpy(&held, bits.bytes + bits.at / BYTE, sizeof(held));
  return held >> bits.at % BYTE;
}

auto coded(Bits bits, Row &row) -> Bits {
  const Whole low = ::ahead(bits) & ((Whole{1} << STATED) - 1);
  const Whole rest = (Whole{1} << low) - 1;
  bits.at += STATED;
  row.fill(0);
  if (low == EVEN) return bits;
  if (low > STEEP) return {bits.bytes, bits.at, false};
  Whole all = 0;
  for (Channel &one : row) {
    const Whole held = ::ahead(bits), ones = Whole(std::countr_one(held));
    const Flag whole = ones >= LONG;
    const Whole value = whole ? held >> LONG & PALETTE::WHOLE
                              : ones << low | (held >> (ones + 1) & rest);
    bits.at += whole ? LONG + DEPTH : ones + 1 + low;
    one = unfolded(Channel(value));
    all |= value;
  }
  bits.good = all <= PALETTE::WHOLE;
  return bits;
}

void added(Row &row, const Row &green) {
  for (Whole x = 0; x < SIDE; ++x) row[x] = Channel(row[x] + green[x]);
}

void laid(Plane &plane, Whole y, const Row &row) {
  const Channel *above = plane.data() + y * WIDE;
  Channel *own = plane.data() + (y + 1) * WIDE;
  for (Whole x = 0; x < SIDE; ++x)
    own[x + 1] = Channel(row[x] + foretold(own[x], above[x + 1], above[x]));
}

template <Whole DEEP>
void unpacked(Body &body, Channel *values) {
  const Whole count = Whole(body.end - body.at);
  std::array<Byte, sizeof(PICTURE::Pixels) + DEEP * ROW> bytes{};
  if (count > sizeof(PICTURE::Pixels)) return JOURNAL::BYTES::refuse(body);
  std::copy_n(body.at, count, bytes.begin());
  Bits bits{bytes.data()};
  std::array<Plane, DEEP> planes{};
  std::array<Row, DEEP> rows;
  for (Whole y = 0; y < SIDE; ++y) {
    for (Whole one = 0; one < DEEP && bits.good; ++one)
      bits = ::coded(bits, rows[one]);
    if (!bits.good || bits.at > count * BYTE)
      return JOURNAL::BYTES::refuse(body);
    if constexpr (DEEP > 1) {
      ::added(rows[0], rows[GREEN]);
      ::added(rows[2], rows[GREEN]);
    }
    for (Whole one = 0; one < DEEP; ++one) ::laid(planes[one], y, rows[one]);
  }
  body.at += (bits.at + BYTE - 1) / BYTE;
  for (Whole at = 0; at < JOURNAL::PLACES; ++at)
    for (Whole one = 0; one < DEEP; ++one)
      values[at * DEEP + one] = planes[one][placed(at)];
}

}  // namespace

void PHOTO::JOURNAL::fine(BYTES::Body &body, PICTURE::Pixels &pixels) {
  ::unpacked<DEEP>(body, &pixels.front().red);
}

void PHOTO::JOURNAL::fine(BYTES::Body &body, PICTURE::Cells &cells) {
  ::unpacked<1>(body, cells.data());
}
