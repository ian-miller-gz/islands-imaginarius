// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.twin.hpp"

#include "session.documents.hpp"

auto PHOTO::SESSION::TWIN::open(Whole document, const String &name) -> Whole {
  if (!DOCUMENTS::GET::stands(document)) return 0;
  return DOCUMENTS::open(
    DOCUMENTS::GET::picture(document), {.name = name, .worked = true});
}
