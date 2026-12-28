// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "tools.shape.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::SHAPE;
using PICTURE::Cell;

struct Pitch {
  Wide most = 0, run = 0;
};
constexpr Wide THOUSAND = 1000;
constexpr Pitch PITCHES[] = {{236, 0}, {721, 2}, {THOUSAND, 1}};

auto pitched(Wide longer, Wide shorter) -> Wide {
  return std::ranges::find_if(
           ::PITCHES,
           [&](const Pitch &pitch) {
             return shorter * ::THOUSAND <= longer * pitch.most;
           })
    ->run;
}

auto counted(Wide longer, Wide run) -> Wide {
  if (run == 0) return longer + 1;
  return std::max<Wide>((longer + 1) / run, 1) * run;
}

auto evened(Cell from, Cell pull, Flag centred) -> Vector<Cell> {
  const Wide across = std::abs(pull.x), down = std::abs(pull.y);
  const Flag wide = across >= down;
  const Wide longer = std::max(across, down);
  const Wide run = ::pitched(longer, std::min(across, down));
  const Wide before = centred ? longer : 0;
  const auto aside = [run](Wide at) { return run == 0 ? 0 : at / run; };
  Vector<Cell> cells;
  for (Wide at = 0; at < ::counted(longer + before, run); ++at) {
    const Wide far = at - before, off = aside(at) - aside(before);
    const Wide x = wide ? far : off, y = wide ? off : far;
    cells.push_back(
      {from.x + (pull.x < 0 ? -x : x), from.y + (pull.y < 0 ? -y : y)});
  }
  return cells;
}

auto pulled(const Line &line) -> Cell {
  const Cell from = held(line.from), to = held(line.to);
  const Cell pull{to.x - from.x, to.y - from.y};
  if (!line.rule.centred) return pull;
  const Wide x = FAR - std::abs(from.x), y = FAR - std::abs(from.y);
  return {std::clamp(pull.x, -x, x), std::clamp(pull.y, -y, y)};
}

}  // namespace

auto PHOTO::TOOLS::SHAPE::cells(const Line &line) -> Vector<Cell> {
  const Cell from = held(line.from), pull = ::pulled(line);
  if (line.rule.even) return ::evened(from, pull, line.rule.centred);
  const Cell to{from.x + pull.x, from.y + pull.y};
  if (!line.rule.centred) return PICTURE::line(from, to);
  return PICTURE::line({from.x - pull.x, from.y - pull.y}, to);
}

auto PHOTO::TOOLS::SHAPE::extent(const Line &line) -> Box {
  const Vector<Cell> way = cells(line);
  const auto [west, east] = std::minmax(way.front().x, way.back().x);
  const auto [north, south] = std::minmax(way.front().y, way.back().y);
  const Wide half = (Wide(line.size) - 1) / 2;
  return {
    west - half, north - half, Whole(east - west) + line.size,
    Whole(south - north) + line.size};
}
