// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::WAND::Choice;
using TOOLS::WAND::Colours;
using WORK::Share;

constexpr Whole PARTS = 16, FINE = 4;

struct Found {
  const Cover &standing;
  Vector<Rows> open;
};

auto counted(
  const Cover &standing, const SEARCH::Reader &read, const Share &share)
  -> Colours {
  const Whole last = tiles(standing.size);
  Vector<Colours> parts(std::min(PARTS, last));
  const Flag made = share(parts.size(), [&](Whole part) {
    for (Whole tile = part; tile < last; tile += PARTS)
      if (const Rows held = rows(standing, tile); held != Rows{})
        TOOLS::WAND::add(parts[part], read(tile), held);
    return true;
  });
  Colours all;
  for (const Colours &one : parts)
    if (made) TOOLS::WAND::add(all, one);
  return all;
}

auto matched(
  Found &found, Colours colours, Whole tolerance, const SEARCH::Reader &read,
  const Share &share) -> Flag {
  const Size size = found.standing.size;
  if (!colours.one) TOOLS::WAND::widen(colours, (tolerance + FINE - 1) / FINE);
  found.open.resize(tiles(size));
  return share(found.open.size(), [&](Whole tile) {
    const Rows room = inside(size, tile), held = rows(found.standing, tile);
    Rows like = held;
    if (held != room)
      like = colours.one ? SEARCH::matches(read(tile), colours.first, tolerance)
                         : TOOLS::WAND::matches(colours, read(tile));
    for (Whole y = 0; y < SIDE; ++y) like[y] = (like[y] | held[y]) & room[y];
    found.open[tile] = like;
    return true;
  });
}

auto taken(const Found &found, Flag every) -> Mask {
  const Size size = found.standing.size;
  FLOOD::Flood flood = FLOOD::create(size, false);
  for (Whole tile = 0; tile < found.open.size(); ++tile)
    if (every)
      put(flood.found, tile, found.open[tile]);
    else
      FLOOD::reach(flood, tile, rows(found.standing, tile));
  const auto open = [&](Whole tile) -> const Rows & {
    return found.open[tile];
  };
  while (!FLOOD::turn(flood, open, found.open.size())) continue;
  return std::move(flood.found);
}

}  // namespace

auto PHOTO::TOOLS::WAND::like(
  const Picture &picture, const Choice &choice, Flag every,
  const WORK::Share &share) -> Cover {
  const Cover none{picture.size};
  if (!picture.selection) return none;
  const SEARCH::Reader read = reader(picture, choice.shown);
  Found found{*picture.selection, {}};
  const Colours colours = ::counted(found.standing, read, share);
  if (!colours.any) return none;
  if (!::matched(found, colours, choice.tolerance, read, share)) return none;
  return edged(::taken(found, every), choice, share);
}
