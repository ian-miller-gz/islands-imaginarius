// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.pen.owed.hpp"

#include <algorithm>

#include "journal.record.hpp"
#include "journal.tile.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;

constexpr Whole HANDFUL = 8;

void written(const Owed &owed, Bytes &out) {
  Bytes body;
  BYTES::whole(body, owed.number);
  if (owed.tile)
    JOURNAL::tile(body, *owed.tile);
  else
    JOURNAL::shade(body, *owed.shade);
  RECORD::add(out, owed.tile ? RECORD::TILE : RECORD::SHADE, body);
}

}  // namespace

auto PHOTO::JOURNAL::PARTS::owed(
  Pen &pen, Bytes &out, Whole count, const Share *share) -> Flag {
  Vector<Bytes> packed((count + ::HANDFUL - 1) / ::HANDFUL);
  const JOURNAL::Part part = [&](Whole one) {
    const Whole from = one * ::HANDFUL;
    for (Whole at = from; at < std::min(from + ::HANDFUL, count); ++at)
      ::written(pen.owed[pen.next + at], packed[one]);
    return true;
  };
  if (share == nullptr || packed.size() < 2)
    for (Whole one = 0; one < packed.size(); ++one) part(one);
  else if (!(*share)(packed.size(), part))
    return false;
  for (const Bytes &one : packed) BYTES::raw(out, one.data(), one.size());
  pen.next += count;
  return true;
}
