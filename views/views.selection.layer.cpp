// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.selection.alpha.hpp"
#include "views.selection.layer.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot UNDRAWN = "note.undrawn", FAINT = "note.faint";
constexpr STRING::Hot LOADED = "act.load";

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind != PICTURE::SELECTED || told.way != DOCUMENTS::DONE)
    return;
  const PICTURE::Selection &made = told.edit.after.selection;
  if (made && SELECTION::faint(*made)) FOOT::note(FOOT::TOLD, ::FAINT);
}

const Flag filed =
  DOCUMENTS::offer({.name = "selection.faint", .told = ::told});

}  // namespace

void PHOTO::VIEWS::SELECTION::load(
  Whole document, Whole layer, From from, Join join) {
  if (!vacant(document)) return;
  const PICTURE::Layer &read =
    PICTURE::layer(DOCUMENTS::GET::picture(document), layer);
  if (from == MASK) {
    if (read.mask) take(document, *read.mask, join, ::LOADED);
    return;
  }
  if (!read.tiles.table) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
  take(
    document, alpha(read.tiles, WORK::CREW::share(0.0f)), join,
    ::LOADED);
}
