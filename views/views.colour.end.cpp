// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.colour.internal.hpp"
#include "views.palette.hpp"
#include "views.texture.hpp"

void PHOTO::VIEWS::COLOUR::end(Flag kept) {
  if (!state().stands) return;
  const Subject subject = state().subject;
  state().kept = kept;
  const Flag swatched = subject.kind == SWATCH;
  if (!swatched && !kept) back(GET::first());
  const Flag lands = swatched && kept && GET::differs() && GET::whole();
  const PHOTO::PALETTE::Palette after = GET::worn(subject.document);
  state().stands = false;
  if (lands) static_cast<void>(PALETTE::take(subject.document, after));
}

void PHOTO::VIEWS::COLOUR::tell() {
  const PHOTO::PALETTE::Colour colour = GET::trial();
  if (!state().stands || colour == std::exchange(state().told, colour)) return;
  state().frames.shown = TEXTURE::GET::frame();
}
