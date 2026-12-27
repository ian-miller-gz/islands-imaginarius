// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>

#include "../composite.hpp"
#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto matted(Channel one, Whole alpha) -> Channel {
  constexpr Whole FULL = PALETTE::WHOLE;
  return Channel((one * alpha + FULL * (FULL - alpha) + FULL / 2) / FULL);
}

auto matted(const Tile &tile) -> Tile {
  auto made = std::make_shared<Pixels>();
  for (Whole at = 0; at < made->size(); ++at) {
    const auto [red, green, blue, alpha] = tile ? (*tile)[at] : Colour{};
    (*made)[at] = {
      ::matted(red, alpha), ::matted(green, alpha), ::matted(blue, alpha),
      alpha};
  }
  return made;
}

auto cleared(const Tile &tile, const Rows &full) -> Flag {
  return drawn(tile) != full || std::ranges::any_of(*tile, [](Colour one) {
           return one.alpha > 0 && one.alpha < PALETTE::WHOLE;
         });
}

}  // namespace

auto PHOTO::PSD::band(const Work &work, Whole number) -> Band {
  const Size size = work.picture.size;
  const Integer from = Integer(number * SIDE);
  const Window window{
    {0, from},
    {Integer(size.w), Integer(std::min(size.h, (number + 1) * SIDE))}};
  Band made;
  Vector<Patch> patches;
  for (const Whole tile : met(size, window)) {
    const Tile shown = COMPOSITE::tile(work.picture, tile);
    made.clear = made.clear || ::cleared(shown, inside(size, tile));
    patches.push_back({tile, ::matted(shown)});
  }
  const Tiles tiles = with({size, nullptr}, patches);
  for (Whole lane = 0; lane <= COLOURS; ++lane)
    made.channels.push_back(rows(tiles, lane, window));
  for (const Saved &saved : work.picture.saved)
    made.channels.push_back(rows(*saved.mask, window));
  return made;
}

void PHOTO::PSD::merged(Bytes &out, const Work &work, Flag clear) {
  put(out, RUNS, 2);
  const Whole all = work.bands.front().channels.size();
  for (const auto part : {&Band::Rows::counts, &Band::Rows::bytes})
    for (Whole channel = 0; channel < all; ++channel) {
      if (channel == COLOURS && !clear) continue;
      for (const Band &band : work.bands)
        put(out, band.channels[channel].*part);
    }
}
