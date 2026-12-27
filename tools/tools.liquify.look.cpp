// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.liquify.look.hpp"

#include <algorithm>

#include "tools.liquify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;

struct Owed {
  Whole tile = 0;
  std::uint64_t mark = 0;
};

auto owed(const Look &look, const Mesh &mesh, const Vector<Whole> &tiles)
  -> Vector<Owed> {
  Vector<Owed> made;
  for (const Whole tile : tiles) {
    const PICTURE::Cell corner = PICTURE::corner(look.before.size, tile);
    const std::uint64_t now = mark(mesh, look.before.level, corner);
    if (now != look.marks[tile]) made.push_back({tile, now});
  }
  return made;
}

auto laid(const Look &look, const Mesh &mesh, const Owed &one)
  -> PICTURE::Tile {
  const PICTURE::Picture &before = look.before;
  if (one.mark == 0) return PICTURE::target(before, one.tile);
  Drawn from;
  draw(
    mesh, before.level, PICTURE::corner(before.size, one.tile), from);
  const PICTURE::Tile made =
    drawn(before, one.tile, from, before.face == PICTURE::BODY);
  return PICTURE::mixed(before, one.tile, made, PICTURE::whole());
}

}  // namespace

auto PHOTO::TOOLS::LIQUIFY::look(const PICTURE::Picture &before) -> Look {
  return {before, before, Vector<std::uint64_t>(PICTURE::tiles(before.size))};
}

void PHOTO::TOOLS::LIQUIFY::follow(
  Look &look, const Mesh &mesh, const Vector<Whole> &tiles,
  const WORK::Share &share) {
  const Vector<::Owed> owed = ::owed(look, mesh, tiles);
  if (owed.empty()) return;
  Vector<PICTURE::Patch> made(owed.size());
  share(owed.size(), [&](Whole part) {
    made[part] = {owed[part].tile, ::laid(look, mesh, owed[part])};
    return true;
  });
  for (const ::Owed &one : owed) look.marks[one.tile] = one.mark;
  look.shown = PICTURE::put(look.shown, made);
  ++look.version;
}

auto PHOTO::TOOLS::LIQUIFY::mark(
  const Mesh &mesh, Whole level, PICTURE::Cell corner) -> std::uint64_t {
  constexpr std::uint64_t BASE = 0xcbf29ce484222325, TIMES = 0x100000001b3;
  const Whole row = across(mesh), rows = mesh.knots.size() / row;
  const Whole side = Whole{1} << level;
  const Whole x = Whole(corner.x) / PICTURE::SIDE << level;
  const Whole y = Whole(corner.y) / PICTURE::SIDE << level;
  std::uint64_t sum = BASE;
  Flag rests = true;
  for (Whole j = y; j <= std::min(y + side, rows - 1); ++j)
    for (Whole i = x; i <= std::min(x + side, row - 1); ++i) {
      const Knot &one = mesh.knots[j * row + i];
      rests = rests && one == nullptr;
      sum = (sum ^ (one ? one->number : 0)) * TIMES;
    }
  return rests ? 0 : sum | 1;
}
