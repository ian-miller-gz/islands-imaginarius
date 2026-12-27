// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.clip.hpp"
#include "layers.copies.hpp"

void PHOTO::VIEWS::CLIP::paste(Whole document) {
  LAYERS::paste(document, false);
}

void PHOTO::VIEWS::CLIP::home(Whole document) {
  LAYERS::paste(document, true);
}
