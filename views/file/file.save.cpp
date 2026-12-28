// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "file.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::FILING;

constexpr STRING::Hot OVER = "file.over", CHANGED = "file.changed";
constexpr Whole REPLACE = 0, ELSEWHERE = 1, STAY = 2;

KEPT::Landed asked;

void raised(STRING::Hot whose, const Vector<String> &ids) {
  Vector<String> answers;
  for (const String &id : ids) answers.push_back(PHOTO::TEXT::get(id));
  DOCUMENTS::front(::asked.document);
  QUESTION::raise(
    whose,
    {.text = PHOTO::TEXT::fill(whose, {FILES::named(::asked.path)}),
     .answers = answers},
    FILING::DOOR);
}

void saved(const KEPT::Landed &landed) {
  if (landed.answer == KEPT::DONE)
    return FOOT::note(
      FOOT::TOLD,
      KEPT::GET::image(landed.document).empty() ? "note.saved"
                                                : "note.saved.image",
      {FILES::named(landed.path)});
  FILES::refused(landed);
  if (!DOCUMENTS::GET::stands(landed.document)) return;
  if (landed.answer == KEPT::STANDS)
    return FILING::over(landed.document, landed.path);
  ::asked = landed;
  if (landed.answer == KEPT::CHANGED)
    return ::raised(
      ::CHANGED, {"file.replace", "file.save.as", "question.cancel"});
  FILING::ask(landed.document, landed.path);
}

void answered() {
  const auto &[kind, answer, document, path, lost] = ::asked;
  const Whole over = QUESTION::taken(::OVER);
  const Whole changed = QUESTION::taken(::CHANGED);
  if (!DOCUMENTS::GET::stands(document)) return;
  if (over == ::REPLACE || changed == ::REPLACE)
    KEPT::save(document, path, true);
  if (over == ::ELSEWHERE) FILING::ask(document, path);
  if (changed == ::ELSEWHERE) FILING::ask(document);
  if (changed == ::STAY) LEAVING::stay();
}

}  // namespace

void PHOTO::VIEWS::FILING::over(Whole document, const String &path) {
  ::asked = {.kind = KEPT::SAVED, .document = document, .path = path};
  ::raised(::OVER, {"file.replace", "question.cancel"});
}

void PHOTO::VIEWS::FILING::landed() {
  ::answered();
  for (const KEPT::Landed &one : KEPT::GET::landed()) {
    if (one.kind == KEPT::OPENED) FILES::refused(one);
    if (one.kind == KEPT::OPENED && one.lost)
      FOOT::note(FOOT::TOLD, "note.lost");
    if (one.kind == KEPT::SAVED) ::saved(one);
  }
}
