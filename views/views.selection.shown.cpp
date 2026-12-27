// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "split/split.hpp"
#include "views.ants.hpp"
#include "views.frame.hpp"
#include "views.regions.hpp"
#include "views.selection.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 960;

Whole covered = 0;

void followed() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const Whole document = REGIONS::GET::document(region);
    if (document == 0) continue;
    const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
    ANTS::show(
      document, ANTS::STANDING,
      document == ::covered || picture.face == PICTURE::QUICK
        ? nullptr
        : picture.selection);
  }
  ::covered = 0;
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "selection.shown",
    .stage = TURN,
    .rank = ::SHOWN,
    .turn = ::followed});

}  // namespace

void PHOTO::VIEWS::SELECTION::cover(Whole document) { ::covered = document; }
