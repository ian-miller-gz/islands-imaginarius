// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.paint.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::BATCH;

constexpr std::uint32_t FULL = PALETTE::WHOLE;

auto grained(const Shade &cover, Float weight, Cell corner) -> Shade {
  Cells made;
  for (Whole at = 0; at < made.size(); at += BATCH) {
    COMPOSITE::Amount some =
      COMPOSITE::amount(cover->data() + at, 1.0f, weight);
    COMPOSITE::grain(some, {corner.x, corner.y + Integer(at / SIDE)});
    for (Whole each = 0; each < BATCH; ++each)
      made[at + each] = some[each] > 0.0f ? PALETTE::WHOLE : Channel{0};
  }
  return shade(made);
}

}  // namespace

auto PHOTO::TOOLS::thinned(const Paint &paint, const Shade &cover, Cell corner)
  -> Shade {
  if (!cover || paint.opacity == 0) return nullptr;
  if (paint.manner == OVER && paint.blend == DISSOLVE)
    return ::grained(cover, Float(paint.opacity) / Float(::FULL), corner);
  if (paint.opacity == PALETTE::WHOLE) return cover;
  const std::uint32_t by = paint.opacity;
  Cells made;
  const Channel *from = cover->data();
  for (Channel &to : made) to = Channel((*from++ * by + ::FULL / 2) / ::FULL);
  return shade(made);
}
