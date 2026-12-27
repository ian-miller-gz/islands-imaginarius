// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"
#include "saved.hpp"
#include "saved.kept.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ADDED = "act.save", GONE = "act.save.delete";
constexpr STRING::Hot NAMED = "act.save.name", LOADED = "act.load";
constexpr STRING::Hot SAID = "note.kept", NOTHING = "note.unselected";

template <typename Act>
auto applied(Whole document, const Act &act) -> Flag {
  if (!SELECTION::vacant(document)) return false;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  return DOCUMENTS::apply(document, act(picture)) == DOCUMENTS::LAID;
}

}  // namespace

void PHOTO::VIEWS::SAVED::save(Whole document, const String &name) {
  if (!DOCUMENTS::GET::picture(document).selection)
    return FOOT::note(FOOT::TOLD, ::NOTHING);
  const Flag laid = ::applied(document, [&name](const Picture &picture) {
    return VIEWS::SAVED::added(picture, name, ::ADDED);
  });
  if (laid)
    FOOT::note(
      FOOT::TOLD, ::SAID,
      {DOCUMENTS::GET::picture(document).saved.back().name});
}

void PHOTO::VIEWS::SAVED::load(
  Whole document, Whole place, TOOLS::SELECT::Join join) {
  if (!SELECTION::vacant(document)) return;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  if (place >= picture.saved.size()) return;
  const PICTURE::Selection kept = picture.saved[place].mask;
  if (kept) SELECTION::take(document, *kept, join, ::LOADED);
}

void PHOTO::VIEWS::SAVED::remove(Whole document, Whole place) {
  static_cast<void>(::applied(document, [place](const Picture &picture) {
    return VIEWS::SAVED::removed(picture, place, ::GONE);
  }));
}

void PHOTO::VIEWS::SAVED::rename(
  Whole document, Whole place, const String &name) {
  static_cast<void>(::applied(document, [&](const Picture &picture) {
    return VIEWS::SAVED::renamed(picture, place, name, ::NAMED);
  }));
}
