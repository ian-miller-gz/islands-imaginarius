// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::FILING;
namespace SENT = SESSION::EXPORT;

constexpr STRING::Hot BAR = "export.done", OVER = "export.over";

KEPT::Landed asked;

auto control() -> RAISED::Control {
  return EXPORT::stands() ? RAISED::Control{EXPORT::NAME, EXPORT::WRITE}
                          : RAISED::Control{"photo", "door.export"};
}

void raised(const KEPT::Landed &landed) {
  ::asked = landed;
  QUESTION::raise(
    ::OVER,
    {.text = PHOTO::TEXT::fill("file.over", {FILES::named(landed.path)}),
     .answers =
       {PHOTO::TEXT::get("file.replace"), PHOTO::TEXT::get("question.cancel")},
     .enter = 1},
    ::control());
}

void written(const KEPT::Landed &landed) {
  if (landed.answer == KEPT::STANDS) return ::raised(landed);
  if (landed.answer != KEPT::DONE) return FILES::refused(landed);
  FOOT::note(
    FOOT::TOLD, landed.lost ? "note.exported.less" : "note.exported.as",
    {FILES::named(landed.path)});
  if (EXPORT::stands() && EXPORT::standing().document == landed.document)
    RAISED::lower();
}

}  // namespace

void PHOTO::VIEWS::EXPORT::write(GUI::Handle page) {
  const auto &[document, folder, name, choice, size] = standing();
  const Flag fits = SENT::GET::fits(SENT::GET::sides(document, choice), choice);
  Flag working = SENT::GET::working(document);
  if (GUI::GET::clicked(page, WRITE)) {
    if (working)
      SENT::halt(document);
    else if (fits)
      SENT::write(document, folder + "/" + name, choice, false);
    working = SENT::GET::working(document);
  }
  GUI::set(
    page, WRITE,
    GUI::Text{PHOTO::TEXT::get(working ? "question.cancel" : WRITE)});
  GUI::set(page, WRITE, GUI::Style{fits || working ? "call" : "place.idle"});
  GUI::set(page, CANCEL, GUI::Visibility{!working});
  GUI::set(page, ::BAR, GUI::Visibility{working});
  GUI::set(page, ::BAR, GUI::Fraction{SENT::GET::done(document)});
}

void PHOTO::VIEWS::EXPORT::landed() {
  if (QUESTION::taken(::OVER) == 0) {
    const auto [path, choice] = SENT::GET::asked(::asked.document);
    SENT::write(::asked.document, path, choice, true);
  }
  for (const KEPT::Landed &one : KEPT::GET::landed())
    if (one.kind == KEPT::EXPORTED) ::written(one);
}
