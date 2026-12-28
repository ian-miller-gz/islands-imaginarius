// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.clip.hpp"
#include "views.piece.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto drawable(const PICTURE::Picture &picture) -> Flag {
  return PICTURE::barred(picture, picture.aimed).layer == NONE;
}

}  // namespace

auto PHOTO::VIEWS::CLIP::GET::copies(Whole document) -> Flag {
  return DOCUMENTS::GET::stands(document) && !working(document);
}

auto PHOTO::VIEWS::CLIP::GET::working(Whole document) -> Flag {
  return !PIECE::GET::idle(document);
}

auto PHOTO::VIEWS::CLIP::GET::clears(Whole document) -> Flag {
  if (!copies(document)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return picture.piece || (picture.selection && ::drawable(picture));
}

auto PHOTO::VIEWS::CLIP::GET::pastes(Whole document) -> Flag {
  return copies(document) && SESSION::CLIPBOARD::GET::held();
}
