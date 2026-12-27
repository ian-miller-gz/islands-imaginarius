// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.modify.internal.hpp"

auto PHOTO::TOOLS::MODIFY::modified(
  const PICTURE::Cover &cover, Act act, Float by, const Share &share)
  -> PICTURE::Cover {
  const Window box = PICTURE::box(cover);
  if (!(by > 0.0f) || box.to.x <= box.from.x) return cover;
  switch (act) {
    case FEATHER:
      return feathered(cover, by, share);
    case EXPAND:
      return expanded(cover, by, share);
    case CONTRACT:
      return contracted(cover, by, share);
    case SMOOTH:
      return smoothed(cover, by, share);
    case BORDER:
      return bordered(cover, by, share);
  }
  return cover;
}
