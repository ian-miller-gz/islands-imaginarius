// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.surface.sight.hpp"

namespace {
PHOTO::VIEWS::SURFACE::Lens held = nullptr;
}

void PHOTO::VIEWS::SURFACE::lens(Lens seen) { ::held = seen; }

auto PHOTO::VIEWS::SURFACE::seen(
  Whole document, const PICTURE::Picture &picture) -> PICTURE::Picture {
  return ::held == nullptr ? picture : ::held(document, picture);
}
