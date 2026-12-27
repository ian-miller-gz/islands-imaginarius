// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "move.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

void PHOTO::VIEWS::MOVE::pick(Whole document, PICTURE::Cell at) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (picture.piece || picture.selection) return;
  Whole found = COMPOSITE::under(picture, at);
  if (found == 0) return;
  if (choice().whom == GROUP) found = TOOLS::MOVE::outermost(picture, found);
  if (found != picture.aimed && !std::ranges::contains(picture.chosen, found))
    DOCUMENTS::aim(document, found);
}
