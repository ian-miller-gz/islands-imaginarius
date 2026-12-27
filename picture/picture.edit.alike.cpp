// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>
#include <tuple>

#include "picture.edit.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto placed(const Piece &piece) {
  return std::tuple(
    piece.layer, piece.x, piece.y, piece.flipped, piece.quarters, piece.scale,
    piece.cover, piece.chosen, piece.moved);
}

template <typename List>
auto matched(const List &one, const List &other) -> Flag {
  return std::ranges::equal(one, other, [](const auto &a, const auto &b) {
    return PICTURE::alike(a, b);
  });
}

auto matched(const Vector<Saved> &one, const Vector<Saved> &other) -> Flag {
  return std::ranges::equal(one, other, [](const Saved &a, const Saved &b) {
    return a.name == b.name && PICTURE::alike(a.mask, b.mask);
  });
}

}  // namespace

auto PHOTO::PICTURE::alike(const Tile &one, const Tile &other) -> Flag {
  if (one == other) return true;
  return one && other &&
         std::memcmp(one->data(), other->data(), sizeof(Pixels)) == 0;
}

auto PHOTO::PICTURE::alike(const Tiles &one, const Tiles &other) -> Flag {
  if (one.size != other.size) return false;
  if (one.table == other.table) return true;
  for (Whole tile = 0; tile < tiles(one.size); ++tile)
    if (!alike(at(one, tile), at(other, tile))) return false;
  return true;
}

auto PHOTO::PICTURE::alike(const Selection &one, const Selection &other)
  -> Flag {
  return one == other || (one && other && alike(*one, *other));
}

auto PHOTO::PICTURE::alike(const Rule &one, const Rule &other) -> Flag {
  return one == other || (one && other && *one == *other);
}

auto PHOTO::PICTURE::alike(const Layer &one, const Layer &other) -> Flag {
  return one.number == other.number && one.facts == other.facts &&
         one.form == other.form && alike(one.rule, other.rule) &&
         ::matched(one.effects, other.effects) && alike(one.mask, other.mask) &&
         alike(one.tiles, other.tiles) && alike(one.beyond, other.beyond);
}

auto PHOTO::PICTURE::alike(
  const std::shared_ptr<const Beyond> &one,
  const std::shared_ptr<const Beyond> &other) -> Flag {
  if (one == other) return true;
  return one && other && one->from == other->from &&
         alike(one->tiles, other->tiles) && alike(one->mask, other->mask);
}

auto PHOTO::PICTURE::alike(
  const std::shared_ptr<const Piece> &one,
  const std::shared_ptr<const Piece> &other) -> Flag {
  if (one == other) return true;
  return one && other && ::placed(*one) == ::placed(*other) &&
         alike(one->tiles, other->tiles) && alike(one->mask, other->mask) &&
         alike(one->hole.tiles, other->hole.tiles) &&
         alike(one->hole.selection, other->hole.selection);
}

auto PHOTO::PICTURE::none(const Edit &edit) -> Flag {
  const Picture &before = edit.before, &after = edit.after;
  return before.size == after.size && before.cell == after.cell &&
         before.guides == after.guides && before.dots == after.dots &&
         ::matched(before.saved, after.saved) &&
         ::matched(before.layers, after.layers) &&
         alike(before.selection, after.selection) &&
         alike(before.piece, after.piece) && before.palette == after.palette;
}
