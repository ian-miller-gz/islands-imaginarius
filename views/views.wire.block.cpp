// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.wire.block.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWPORT::Point;
using VIEWPORT::Window;
using WIRE::Piece;

constexpr Float RIM = 1.0f;
constexpr Float NEAR = 0.01f;
constexpr Float LEAST = 0.5f;

auto settled(Float place) -> Float { return std::floor(place) + 0.5f; }

struct Laid {
  Point from, to;
  Float half = 0.5f;
};

auto laid(const Piece &piece, const WIRE::View &view) -> Laid {
  const auto placed = [&](Point at) {
    return Point{view.left + at.x * view.scale, view.top + at.y * view.scale};
  };
  Laid made{placed(piece.from), placed(piece.to)};
  const Float wide = piece.thick ? piece.wide * view.scale : piece.wide;
  made.half = std::max(wide, ::LEAST) / 2.0f;
  if (std::abs(made.from.x - made.to.x) < ::NEAR)
    made.from.x = made.to.x = ::settled(made.from.x);
  if (std::abs(made.from.y - made.to.y) < ::NEAR)
    made.from.y = made.to.y = ::settled(made.from.y);
  return made;
}

auto box(const Laid &one) -> Window {
  const Float more = one.half + ::RIM;
  return {
    {std::min(one.from.x, one.to.x) - more,
     std::min(one.from.y, one.to.y) - more},
    {std::max(one.from.x, one.to.x) + more,
     std::max(one.from.y, one.to.y) + more}};
}

auto apart(const Window &one, const Window &other) -> Flag {
  return one.from.x >= other.to.x || one.to.x <= other.from.x ||
         one.from.y >= other.to.y || one.to.y <= other.from.y;
}

void widened(WIRE::Block &block, const Window &box, const Window &crop) {
  const Window cut{
    {std::max(box.from.x, crop.from.x), std::max(box.from.y, crop.from.y)},
    {std::min(box.to.x, crop.to.x), std::min(box.to.y, crop.to.y)}};
  auto &[from, to] = block.box;
  if (block.count == 0) return void(block.box = cut);
  from = {std::min(from.x, cut.from.x), std::min(from.y, cut.from.y)};
  to = {std::max(to.x, cut.to.x), std::max(to.y, cut.to.y)};
}

}  // namespace

auto PHOTO::VIEWS::WIRE::blocks(const Vector<Piece> &pieces, const View &view)
  -> Vector<Block> {
  Vector<Block> made;
  for (const Piece &piece : pieces) {
    const Laid one = ::laid(piece, view);
    const Window box = ::box(one);
    if (::apart(box, view.crop)) continue;
    if (made.empty() || made.back().count == BLOCK) made.emplace_back();
    Block &block = made.back();
    ::widened(block, box, view.crop);
    block.lines.ends[block.count] = {
      one.from.x, one.from.y, one.to.x, one.to.y};
    block.lines.looks[block.count] = {one.half, Float(piece.ink), 0.0f, 0.0f};
    ++block.count;
  }
  return made;
}
