// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.surface.internal.hpp"

auto PHOTO::VIEWS::SURFACE::old(Whole region, const Look &look, Whole level)
  -> const Screen * {
  const Screen *best = nullptr;
  const auto away = [&](const Screen &one) {
    return one.level > level ? 2 * (one.level - level)
                             : 2 * (level - one.level) + 1;
  };
  for (const Screen &one : screens()) {
    if (one.document != look.document) continue;
    if (one.region != NONE && one.region != region) continue;
    if (one.level + 2 < level || (best && away(*best) <= away(one))) continue;
    if (written(one, viewed(look, one.size, one.level))) best = &one;
  }
  return best;
}
