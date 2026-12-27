// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "session.documents.internal.hpp"

void PHOTO::SESSION::DOCUMENTS::choose(
  Whole document, Whole aimed, Vector<Whole> chosen, PICTURE::Face face) {
  Document *found = held(document);
  if (found == nullptr) return;
  PICTURE::Picture &picture = found->picture;
  if (PICTURE::place(picture, aimed) == NONE) return;
  const PICTURE::Picture before = picture;
  PICTURE::aim(picture, aimed, std::move(chosen), face);
  if (
    picture.aimed == before.aimed && picture.chosen == before.chosen &&
    picture.face == before.face)
    return;
  tell(hearers(), &Hearer::aimed, document);
}

void PHOTO::SESSION::DOCUMENTS::aim(Whole document, Whole layer) {
  choose(document, layer, {}, PICTURE::BODY);
}
