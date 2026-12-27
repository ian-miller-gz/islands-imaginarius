// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.parts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using PICTURE::Layer;
using PICTURE::Picture;

auto alike(const Layer &one, const Layer &other) -> Flag {
  return one.number == other.number && one.facts == other.facts &&
         one.tiles.size == other.tiles.size &&
         one.tiles.table == other.tiles.table && one.form == other.form &&
         one.mask == other.mask && one.rule == other.rule &&
         one.effects == other.effects && one.beyond == other.beyond;
}

auto noted(const Picture &before, const Picture &after) -> Flag {
  return before.dots != after.dots || before.guides != after.guides ||
         !std::ranges::equal(
           before.saved, after.saved,
           [](const PICTURE::Saved &one, const PICTURE::Saved &other) {
             return one.name == other.name && one.mask == other.mask;
           });
}

auto parted(const Picture &before, const Picture &after) -> Whole {
  const auto part = [](PARTS::Part part, Flag differs) {
    return differs ? Whole(part) : 0;
  };
  return part(PARTS::SIZE, before.size != after.size) |
         part(PARTS::CELL, before.cell != after.cell) |
         part(PARTS::NEXT, before.next != after.next) |
         part(
           PARTS::STACK,
           !std::ranges::equal(before.layers, after.layers, ::alike)) |
         part(PARTS::SELECTION, before.selection != after.selection) |
         part(PARTS::PIECE, before.piece != after.piece) |
         part(PARTS::PALETTE, before.palette != after.palette) |
         part(PARTS::NOTES, ::noted(before, after));
}

void palette(Bytes &out, const PALETTE::Palette &palette) {
  PARTS::name(out, palette.name);
  BYTES::whole(out, palette.swatches.size());
  for (const auto &[red, green, blue, name] : palette.swatches) {
    for (const PALETTE::Channel channel : {red, green, blue})
      BYTES::fixed(out, channel, sizeof(channel));
    PARTS::name(out, name);
  }
}

void numbers(Bytes &out, const Vector<Whole> &numbers) {
  for (const Whole number : numbers) BYTES::whole(out, number);
}

}  // namespace

void PHOTO::JOURNAL::PARTS::add(
  Making &making, const Picture &before, const Picture &after) {
  Bytes &out = making.out;
  const Whole parts = ::parted(before, after);
  ::numbers(out, {parts, after.aimed});
  if ((parts & SIZE) != 0) ::numbers(out, {after.size.w, after.size.h});
  if ((parts & CELL) != 0)
    ::numbers(out, {after.cell.w, after.cell.h, after.cell.x, after.cell.y});
  if ((parts & NEXT) != 0) ::numbers(out, {after.next});
  if ((parts & STACK) != 0) layers(making, before, after);
  if ((parts & SELECTION) != 0)
    cover(making, before.selection, after.selection);
  if ((parts & PIECE) != 0) piece(making, before, after);
  if ((parts & PALETTE) != 0) ::palette(out, after.palette);
  if ((parts & NOTES) != 0) notes(making, before, after);
}
