// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cstdint>

#include "psd.bytes.hpp"

namespace {
using namespace PHOTO::PSD;

constexpr Whole MOST = 128;
constexpr Whole WORTH = 3;
constexpr Whole SUM = 257, PLAIN = 128;

auto run(const Byte *row, Whole at, Whole count) -> Whole {
  const Whole end = std::min(count, at + ::MOST);
  Whole to = at + 1;
  while (to < end && row[to] == row[at]) ++to;
  return to - at;
}

}  // namespace

void PHOTO::PSD::runs(Bytes &out, const Byte *row, Whole count) {
  for (Whole at = 0; at < count;) {
    const Whole same = ::run(row, at, count);
    if (same >= ::WORTH) {
      out.push_back(Byte(::SUM - same));
      out.push_back(row[at]);
      at += same;
      continue;
    }
    const Whole from = at, end = std::min(count, at + ::MOST);
    while (at < end) {
      const Whole next = ::run(row, at, count);
      if (next >= ::WORTH) break;
      at = std::min(at + next, end);
    }
    out.push_back(Byte(at - from - 1));
    out.insert(out.end(), row + from, row + at);
  }
}

void PHOTO::PSD::unpacked(Body row, Byte *out, Whole count) {
  Whole at = 0;
  while (at < count && row.at < row.end) {
    const Whole mark = std::uint8_t(*row.at++);
    if (mark == ::PLAIN) continue;
    const Whole asked = mark < ::PLAIN ? mark + 1 : ::SUM - mark;
    const Whole room = std::min(asked, count - at);
    if (mark < ::PLAIN) {
      const Whole held = std::min(room, left(row));
      std::copy_n(row.at, held, out + at);
      std::fill_n(out + at + held, room - held, Byte{});
      row.at += std::min(asked, left(row));
    } else {
      std::fill_n(out + at, room, row.at < row.end ? *row.at : Byte{});
      row.at += std::min<Whole>(1, left(row));
    }
    at += room;
  }
  std::fill_n(out + at, count - at, Byte{});
}
