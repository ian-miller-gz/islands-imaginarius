// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "../cartridge.hpp"
#include "bake.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::BAKE;

constexpr Whole LEAST = 4, MOST = 16, GATHERED = 8;

auto halo(const Work &work) -> Whole {
  if (!work.kernel || work.row->need == nullptr) return 0;
  constexpr Window one{{0, 0}, {Integer(SIDE), Integer(SIDE)}};
  const Window need = work.row->need(*work.want.rule, one, work.place);
  return Whole(std::max(
    {one.from.x - need.from.x, one.from.y - need.from.y, need.to.x - one.to.x,
     need.to.y - one.to.y, Integer{0}}));
}

auto side(const Work &work) -> Whole {
  if (work.gather) return ::GATHERED;
  return std::clamp(std::bit_ceil(2 * ::halo(work)) / SIDE, ::LEAST, ::MOST);
}

auto barred(const Work &work, Whole tile) -> Flag {
  return !work.want.kept && !weight(work.before, tile);
}

void take(Block &block, Whole tile, Cell corner) {
  const Integer side = Integer(SIDE);
  const Cell end{corner.x + side, corner.y + side};
  Window &all = block.window;
  if (block.tiles.empty()) all = {corner, end};
  all.from = {std::min(all.from.x, corner.x), std::min(all.from.y, corner.y)};
  all.to = {std::max(all.to.x, end.x), std::max(all.to.y, end.y)};
  block.tiles.push_back(tile);
}

auto away(const Block &block, const Window &view) -> double {
  const auto &[from, to] = block.window;
  const double x = double(from.x + to.x) - double(view.from.x + view.to.x);
  const double y = double(from.y + to.y) - double(view.from.y + view.to.y);
  return x * x + y * y;
}

}  // namespace

auto PHOTO::BAKE::blocks(const Work &work, const Window *view)
  -> Vector<Block> {
  const Size size = work.before.size;
  const Window seen = view == nullptr ? window(size) : *view;
  const Whole wide = across(size), side = ::side(work);
  Map<Whole, Whole> places;
  Vector<Block> blocks;
  for (const Whole tile : met(size, seen)) {
    if (::barred(work, tile)) continue;
    const Whole x = tile % wide / side, y = tile / wide / side;
    const auto [found, fresh] = places.try_emplace(y * wide + x, blocks.size());
    if (fresh) blocks.emplace_back();
    ::take(blocks[found->second], tile, corner(size, tile));
  }
  std::ranges::stable_sort(blocks, {}, [&seen](const Block &block) {
    return ::away(block, seen);
  });
  return blocks;
}
