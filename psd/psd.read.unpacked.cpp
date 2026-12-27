// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cstdint>

#include "../convert.hpp"
#include "psd.read.file.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole SHORT = 2, EIGHT = 8, DEEP = 65535, HALF = DEEP / 2;
constexpr Whole AREA = 4 * PICTURE::AREA;

auto wide(const Packed &packed) -> Whole {
  return Whole(packed.room.to.x - packed.room.from.x) * packed.depth / ::EIGHT;
}

auto high(const Packed &packed) -> Whole {
  return Whole(packed.room.to.y - packed.room.from.y);
}

void summed(Byte *row, Whole count, Whole deep) {
  Whole sum = 0;
  for (Whole at = 0; at + deep <= count; at += deep) {
    Whole one = 0;
    for (Whole byte = 0; byte < deep; ++byte)
      one = one << ::EIGHT | std::uint8_t(row[at + byte]);
    sum += one;
    for (Whole byte = 0; byte < deep; ++byte)
      row[at + byte] = Byte(sum >> (deep - 1 - byte) * ::EIGHT);
  }
}

auto inflated(const Packed &packed) -> Bytes {
  const Whole all = ::wide(packed) * ::high(packed);
  Bytes rows;
  if (all > ::AREA) return rows;
  const Body &body = packed.bytes;
  if (!CONVERT::inflated(body.at, left(body), all, rows)) return {};
  if (rows.size() != all) return {};
  for (Whole at = 0; packed.method == STEPS && at < all; at += ::wide(packed))
    ::summed(rows.data() + at, ::wide(packed), packed.depth / ::EIGHT);
  return rows;
}

void copied(
  const Byte *row, Whole depth, Whole from, Whole count,
  PICTURE::Channel *out) {
  const auto *bytes = reinterpret_cast<const std::uint8_t *>(row);
  if (depth == ::EIGHT) return void(std::copy_n(bytes + from, count, out));
  for (Whole at = 0; at < count; ++at) {
    const Whole one = (from + at) * ::SHORT;
    const Whole deep = Whole(bytes[one]) << ::EIGHT | bytes[one + 1];
    out[at] = PICTURE::Channel((deep * PALETTE::WHOLE + ::HALF) / ::DEEP);
  }
}

}  // namespace

auto PHOTO::PSD::packed(Body data, const PICTURE::Window &room, Whole depth)
  -> Packed {
  Packed packed{.room = room, .method = whole(data, ::SHORT), .depth = depth};
  if (packed.method == RUNS)
    packed.counts = part(data, ::high(packed) * ::SHORT);
  packed.bytes = data;
  return packed;
}

auto PHOTO::PSD::unpacked(
  const Packed &packed, const PICTURE::Window &seen, Plane &plane) -> Flag {
  const Whole count = Whole(seen.to.x - seen.from.x), wide = ::wide(packed);
  const Whole from = Whole(seen.from.x - packed.room.from.x);
  plane.resize(count * Whole(seen.to.y - seen.from.y));
  const Bytes rows = packed.method >= ZIP ? ::inflated(packed) : Bytes(wide);
  if (packed.method > STEPS || rows.empty()) return false;
  Body lengths = packed.counts;
  Body bytes = packed.method >= ZIP ? body(rows) : packed.bytes;
  Bytes room(wide);
  for (Integer y = packed.room.from.y; y < seen.to.y; ++y) {
    const Flag runs = packed.method == RUNS;
    const Body row = part(bytes, runs ? whole(lengths, ::SHORT) : wide);
    if (!row.good || !lengths.good) return false;
    if (y < seen.from.y) continue;
    if (runs) unpacked(row, room.data(), wide);
    ::copied(
      runs ? room.data() : row.at, packed.depth, from, count,
      plane.data() + Whole(y - seen.from.y) * count);
  }
  return true;
}
