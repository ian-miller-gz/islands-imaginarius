// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "journal.parts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using namespace PHOTO::PICTURE;

auto named(Pen &pen, const Shade &shade) -> Whole {
  if (!shade) return 0;
  return shade == PICTURE::whole() ? 1 : PARTS::numbered(pen, shade) + 1;
}

auto based(
  const Vector<Selection> &masks, const Selection &old, const Cover &now)
  -> Whole {
  if (!old || old->size != now.size || old->rest != now.rest) return 0;
  const auto found = std::ranges::find(masks, old);
  return found == masks.end() ? 0 : Whole(found - masks.begin()) + 1;
}

}  // namespace

void PHOTO::JOURNAL::PARTS::cover(
  Making &making, const Selection &old, const Selection &now) {
  auto &[pen, out, known] = making;
  if (!now) return BYTES::whole(out, NOTHING);
  const auto found = std::ranges::find(known.masks, now);
  if (found != known.masks.end())
    return BYTES::whole(out, KNOWN + Whole(found - known.masks.begin()));
  BYTES::whole(out, WRITTEN);
  const Whole from = ::based(known.masks, old, *now);
  const Cover base = from == 0 ? Cover{now->size, now->rest, nullptr} : *old;
  BYTES::whole(out, from);
  if (from == 0)
    for (const Whole one : {now->size.w, now->size.h, Whole(now->rest)})
      BYTES::whole(out, one);
  Vector<std::pair<Whole, Whole>> dabs;
  for (Whole tile = 0; tile < tiles(now->size); ++tile)
    if (const Shade laid = shade(*now, tile); laid != shade(base, tile))
      dabs.emplace_back(tile, ::named(pen, laid));
  BYTES::whole(out, dabs.size());
  for (Whole least = 0; const auto &[tile, number] : dabs) {
    BYTES::whole(out, tile - least);
    BYTES::whole(out, number);
    least = tile + 1;
  }
  known.masks.push_back(now);
}
