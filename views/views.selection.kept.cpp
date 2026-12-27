// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "views.selection.alpha.hpp"
#include "views.selection.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Cover;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = TOOLS::SELECT;

struct Kept {
  PICTURE::Selection whole;
  PICTURE::Cell at;
  PICTURE::Selection cut;
};
Map<Whole, Kept> kept;

void told(const DOCUMENTS::Told &told) {
  const PICTURE::Edit &edit = told.edit;
  const auto found = ::kept.find(told.document);
  if (edit.kind != PICTURE::FRAMED || found == ::kept.end()) return;
  if (!PICTURE::FRAME::cut(edit)) return void(::kept.erase(found));
  const Flag back = told.way == DOCUMENTS::UNDONE;
  const Integer sign = back ? 1 : -1;
  auto &[whole, at, cut] = found->second;
  at = {at.x + sign * edit.corner.x, at.y + sign * edit.corner.y};
  const PICTURE::Size size = (back ? edit.before : edit.after).size;
  cut = PICTURE::selection(PICTURE::shifted(*whole, at.x, at.y, size));
}

const Flag filed = DOCUMENTS::offer(
  {.name = "selection", .told = ::told, .closed = [](Whole document) {
     ::kept.erase(document);
   }});

}  // namespace

void PHOTO::VIEWS::SELECTION::all(Whole document) {
  if (vacant(document))
    take(
      document,
      Cover{DOCUMENTS::GET::picture(document).size, PALETTE::WHOLE, nullptr},
      SELECT::NEW, "act.select.all");
}

void PHOTO::VIEWS::SELECTION::none(Whole document) {
  if (!vacant(document)) return;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Selection before = picture.selection;
  Picture after = picture;
  after.selection = nullptr;
  const DOCUMENTS::Answer answer = DOCUMENTS::apply(
    document, PICTURE::edit(
                PICTURE::SELECTED, picture, std::move(after),
                "act.select.none"));
  if (before && answer == DOCUMENTS::LAID)
    ::kept.insert_or_assign(document, Kept{before, {}, before});
}

void PHOTO::VIEWS::SELECTION::rest(Whole document) {
  if (!vacant(document)) return;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  take(
    document, PICTURE::rest(standing(picture)), SELECT::NEW,
    "act.select.invert");
}

void PHOTO::VIEWS::SELECTION::last(Whole document) {
  const PICTURE::Selection before = GET::last(document);
  if (!before || DOCUMENTS::GET::picture(document).selection) return;
  if (vacant(document))
    take(document, *before, SELECT::NEW, "act.select.last");
}

auto PHOTO::VIEWS::SELECTION::GET::last(Whole document) -> PICTURE::Selection {
  const auto found = ::kept.find(document);
  return found == ::kept.end() ? nullptr : found->second.cut;
}
