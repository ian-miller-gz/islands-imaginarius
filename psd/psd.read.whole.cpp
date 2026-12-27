// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <atomic>
#include <utility>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using PICTURE::Channel;

constexpr Whole FULL = PALETTE::WHOLE, LANES = 4, TABLE = 256;

auto coloured(const File &file) -> Whole {
  if (file.mode == RGB) return COLOURS;
  if (file.mode == CMYK) return LANES;
  const Flag table = left(file.colours) >= COLOURS * TABLE;
  return file.mode == GREY || (file.mode == INDEXED && table) ? 1 : 0;
}

void looked(const File &file, std::array<Plane, LANES> &planes) {
  const Plane from = std::move(planes[0]);
  for (Whole lane = 0; lane < COLOURS; ++lane) {
    const Byte *table = file.colours.at + lane * TABLE;
    planes[lane].resize(from.size());
    for (Whole at = 0; at < from.size(); ++at)
      planes[lane][at] = Channel(table[from[at]]);
  }
}

void lit(std::array<Plane, LANES> &planes) {
  const Plane black = std::exchange(planes[COLOURS], {});
  for (Whole lane = 0; lane < COLOURS; ++lane)
    for (Whole at = 0; at < black.size(); ++at)
      planes[lane][at] =
        Channel((planes[lane][at] * black[at] + FULL / 2) / FULL);
}

void cleaned(std::array<Plane, LANES> &planes) {
  const Plane &alpha = planes[COLOURS];
  for (Whole lane = 0; lane < COLOURS; ++lane)
    for (Whole at = 0; at < planes[lane].size(); ++at) {
      const Whole part = alpha[at], white = FULL - part;
      if (part == 0) continue;
      const Whole one = std::max<Whole>(planes[lane][at], white) - white;
      planes[lane][at] =
        Channel(std::min(FULL, (one * FULL + part / 2) / part));
    }
}

}  // namespace

auto PHOTO::PSD::flat(
  const File &file, Flag clear, const Share &share, Read &read) -> Flag {
  const Whole colours = ::coloured(file);
  const Vector<Packed> all = channels(file);
  if (colours == 0 || all.size() < colours) return false;
  const Flag alpha = clear && file.mode != CMYK && all.size() > colours;
  const PICTURE::Window window = PICTURE::window(file.size);
  std::array<Plane, LANES> planes;
  std::atomic<Flag> good{true};
  const Flag made = share(colours + alpha, [&](Whole at) {
    Plane &plane = planes[at < colours ? at : COLOURS];
    if (!unpacked(all[at], window, plane)) good = false;
    return true;
  });
  if (!made || !good) return false;
  if (file.mode == INDEXED) ::looked(file, planes);
  if (file.mode == CMYK) ::lit(planes);
  if (alpha) ::cleaned(planes);
  PICTURE::Layer &layer = read.picture.layers.front();
  layer.tiles = tiled(file.size, window, planes, share);
  if (!alpha) layer.facts.name.clear();
  return true;
}
