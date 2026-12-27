// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "convert.jpeg.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr Whole BEGUN = 0xD0;

void again(Walk &walk) {
  Bits &bits = walk.bits;
  walk.good = walk.good && bits.past <= bits.count && bits.at + 1 < bits.end &&
              *bits.at == 0xFF && (Whole(bits.at[1]) & ~Whole{7}) == ::BEGUN;
  if (!walk.good) return;
  bits = {bits.at + 2, bits.end};
  walk.last = {};
  walk.ended = 0;
}

auto cells(const Walk &walk, Cells &cells, Whole each, Whole row, Whole column)
  -> std::int16_t * {
  const Whole place = walk.scan.planes[each];
  const Plane &plane = walk.frame.planes[place];
  const Whole held = row - cells.from * plane.down;
  return &cells.planes[place][(held * plane.columns + column) * CELLS];
}

void block(Walk &walk, Whole each, std::int16_t *to) {
  const auto &tables = walk.frame.tables;
  std::int32_t &last = walk.last[each];
  if (walk.frame.later) return share(walk, each, last, to);
  whole(
    walk, tables[0][walk.scan.first[each]], tables[1][walk.scan.rest[each]],
    last, to);
}

void unit(Walk &walk, Cells &to, Whole row, Whole column) {
  const Whole again = walk.frame.again;
  if (again != 0 && walk.unit != 0 && walk.unit % again == 0) ::again(walk);
  ++walk.unit;
  if (walk.scan.count == 1)
    return ::block(walk, 0, ::cells(walk, to, 0, row, column));
  for (Whole each = 0; each < walk.scan.count; ++each) {
    const Plane &plane = walk.frame.planes[walk.scan.planes[each]];
    for (Whole at = 0; at < plane.down * plane.across; ++at)
      ::block(
        walk, each,
        ::cells(
          walk, to, each, row * plane.down + at / plane.across,
          column * plane.across + at % plane.across));
  }
}

}  // namespace

auto PHOTO::CONVERT::JPEG::begun(
  const Course &course, const Frame &frame, const Scan &scan)
  -> std::shared_ptr<Walk> {
  const std::uint8_t *from = course.file.data();
  return std::make_shared<Walk>(Walk{
    frame, scan, course.file, {from + course.at, from + course.file.size()}});
}

auto PHOTO::CONVERT::JPEG::walked(Walk &walk, Cells &cells) -> Flag {
  const Plane &plane = walk.frame.planes[walk.scan.planes[0]];
  const Flag lone = walk.scan.count == 1;
  const Whole down = lone ? plane.down : 1;
  const Whole columns =
    lone ? (plane.wide + SIDE - 1) / SIDE : walk.frame.columns;
  const Whole rows = lone ? (plane.high + SIDE - 1) / SIDE : walk.frame.rows;
  const Whole end = std::min((cells.from + cells.count) * down, rows);
  for (Whole row = cells.from * down; row < end && walk.good; ++row)
    for (Whole column = 0; column < columns && walk.good; ++column)
      ::unit(walk, cells, row, column);
  return walk.good;
}

auto PHOTO::CONVERT::JPEG::passed(const Walk &walk) -> Whole {
  const Flag cut = !walk.good || walk.bits.past > walk.bits.count;
  return cut ? 0 : Whole(walk.bits.at - walk.file.data());
}
