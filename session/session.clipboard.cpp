// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.clipboard.hpp"

#include <utility>

namespace {
PHOTO::TOOLS::CLIP::Clip held;
}  // namespace

void PHOTO::SESSION::CLIPBOARD::keep(TOOLS::CLIP::Clip clip) {
  ::held = std::move(clip);
}

auto PHOTO::SESSION::CLIPBOARD::GET::held() -> Flag {
  return ::held.mask != nullptr;
}

auto PHOTO::SESSION::CLIPBOARD::GET::clip() -> const TOOLS::CLIP::Clip& {
  return ::held;
}
