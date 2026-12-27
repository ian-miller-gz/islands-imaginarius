// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using PSD::Bytes, PSD::Band;

constexpr Whole LANES = 4;
constexpr Integer STEP = SIDE;

template <typename Laid>
void walked(Size size, const Window &window, Integer y, const Laid &laid) {
  const Whole first = Whole(y / STEP) * across(size);
  for (Integer x = window.from.x; x < window.to.x;) {
    const Integer end = std::min((x / STEP + 1) * STEP, window.to.x);
    laid(
      first + Whole(x / STEP), Whole(y % STEP * STEP + x % STEP),
      Whole(x - window.from.x), Whole(end - x));
    x = end;
  }
}

void drawn(
  const Tiles &tiles, Whole lane, const Window &window, Integer y, Bytes &row) {
  std::ranges::fill(row, Byte{});
  ::walked(
    tiles.size, window, y, [&](Whole tile, Whole from, Whole to, Whole count) {
      const Tile &held = at(tiles, tile);
      if (!held) return;
      const Byte *bytes = reinterpret_cast<const Byte *>(held->data() + from);
      for (Whole one = 0; one < count; ++one)
        row[to + one] = bytes[one * ::LANES + lane];
    });
}

void covered(const Cover &cover, const Window &window, Integer y, Bytes &row) {
  std::ranges::fill(row, Byte{});
  ::walked(
    cover.size, window, y, [&](Whole tile, Whole from, Whole to, Whole count) {
      const Shade held = shade(cover, tile);
      if (held)
        for (Whole one = 0; one < count; ++one)
          row[to + one] = Byte((*held)[from + one]);
    });
}

template <typename Read>
auto rows(const Window &window, const Read &read) -> Band::Rows {
  Band::Rows made;
  Bytes row(Whole(window.to.x - window.from.x));
  for (Integer y = window.from.y; y < window.to.y; ++y) {
    read(y, row);
    const Whole from = made.bytes.size();
    PSD::runs(made.bytes, row.data(), row.size());
    PSD::put(made.counts, std::int64_t(made.bytes.size() - from), 2);
  }
  return made;
}

}  // namespace

auto PHOTO::PSD::rows(const Tiles &tiles, Whole lane, const Window &window)
  -> Band::Rows {
  return ::rows(window, [&](Integer y, Bytes &row) {
    ::drawn(tiles, lane, window, y, row);
  });
}

auto PHOTO::PSD::rows(const Cover &cover, const Window &window) -> Band::Rows {
  return ::rows(
    window, [&](Integer y, Bytes &row) { ::covered(cover, window, y, row); });
}

auto PHOTO::PSD::packed(const Record &record, Integer id) -> Bytes {
  const Window &window = id == VEIL ? record.veil : record.box;
  Bytes made;
  if (record.place == NONE || window.from.y == window.to.y) {
    put(made, PLAIN, 2);
    return made;
  }
  const Layer &layer = record.wide;
  const Band::Rows packed =
    id == VEIL ? rows(*layer.mask, window)
               : rows(layer.tiles, id == ALPHA ? COLOURS : Whole(id), window);
  put(made, RUNS, 2);
  put(made, packed.counts);
  put(made, packed.bytes);
  return made;
}
