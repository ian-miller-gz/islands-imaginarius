// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "views.piece.hpp"
#include "views.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

WAND::Choice chosen{.tolerance = 32};
WAND::Told last;

}  // namespace

auto PHOTO::VIEWS::WAND::asked() -> Map<Whole, Asked> & {
  static Map<Whole, Asked> rows;
  return rows;
}

void PHOTO::VIEWS::WAND::choose(const Choice &choice) {
  ::chosen = choice;
  ::chosen.tolerance = std::min(choice.tolerance, TOOLS::FILL::MOST);
  ::chosen.corners = false;
}

void PHOTO::VIEWS::WAND::like(Whole document, TOOLS::WAND::Way way) {
  if (GET::working(document) || PIECE::land(document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (!picture.selection) return;
  tell({});
  asked().emplace(
    document, Asked{
                .way = way,
                .layer = picture.aimed,
                .choice = ::chosen,
                .join = TOOLS::SELECT::ADD,
                .since = DISK::GET::clock()});
}

void PHOTO::VIEWS::WAND::press(
  Whole document, PICTURE::Cell at, SELECTION::Join join) {
  if (GET::working(document)) return;
  tell({});
  if (PIECE::land(document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const Flag grey = PICTURE::seat(picture.size, at) == NONE;
  if (grey && join != TOOLS::SELECT::NEW) return;
  asked().emplace(
    document, Asked{
                .at = at,
                .grey = grey,
                .layer = picture.aimed,
                .choice = ::chosen,
                .join = join,
                .since = DISK::GET::clock()});
}

void PHOTO::VIEWS::WAND::tell(const Told &told) { ::last = told; }

auto PHOTO::VIEWS::WAND::GET::choice() -> const Choice & { return ::chosen; }

auto PHOTO::VIEWS::WAND::GET::working(Whole document) -> Flag {
  return asked().contains(document);
}

auto PHOTO::VIEWS::WAND::GET::told() -> const Told & { return ::last; }
