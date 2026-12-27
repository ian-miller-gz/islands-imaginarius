// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
Whole laid = 0, carried = 0, last = 0;
}

auto PHOTO::VIEWS::SURFACE::finish(
  Screen &screen, const Vector<Whole> &tiles, Float seconds) -> Flag {
  if (!tiles.empty() && !make(screen, tiles, seconds)) return false;
  carry(screen, tiles);
  return true;
}

void PHOTO::VIEWS::SURFACE::count(Whole laid, Whole carried) {
  ::laid += laid;
  ::carried += carried;
  if (carried != 0) ::last = TEXTURE::GET::frame();
}

auto PHOTO::VIEWS::SURFACE::GET::lays() -> Whole { return ::laid; }

auto PHOTO::VIEWS::SURFACE::GET::uploads() -> Whole { return ::carried; }

auto PHOTO::VIEWS::SURFACE::GET::last() -> Whole { return ::last; }
