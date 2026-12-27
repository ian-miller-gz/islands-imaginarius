// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.chooser.names.hpp"

#include <island/gui/dialog.hpp>

#include "../../text.hpp"
#include "raised.internal.hpp"
#include "raised.menu.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace NATIVE = GUI::DIALOG;

constexpr STRING::Hot PAGE = "chooser", SOURCE = "islands.dialog",
                      FRAME = "frame";
constexpr Float WIDE = 460.0f, DEEP = 380.0f;
constexpr NATIVE::Mode MODES[] = {NATIVE::OPEN, NATIVE::SAVE};

STRING::Hot name = "";
RAISED::Hung hung;
Map<String, String> answers;

void answered(const String &path) {
  ::answers[::name] = path;
  ::name = "";
}

void laid() {
  RAISED::hang(::hung, ::WIDE, ::DEEP);
  const GUI::Handle page = GUI::GET::document(::SOURCE);
  GUI::set(page, ::FRAME, GUI::NORTHWEST);
  GUI::set(page, ::FRAME, GUI::Position{::hung.box.x, ::hung.box.y});
  static_cast<void>(NATIVE::place(ROOM::placed(ROOM::GET::window())));
}

auto polled() -> Flag {
  if (*::name == '\0') return false;
  if (NATIVE::GET::active()) ::laid();
  const NATIVE::Result result = NATIVE::poll();
  if (result == NATIVE::ACCEPTED) ::answered(CHOOSER::whole(NATIVE::GET::path()));
  if (result == NATIVE::CANCELLED || result == NATIVE::INACTIVE) ::answered("");
  if (result != NATIVE::PENDING) return result != NATIVE::INACTIVE;
  if (CHOOSER::named(GUI::GET::document(::SOURCE))) {
    ::answered(CHOOSER::whole(NATIVE::GET::path()));
    NATIVE::close();
  }
  return true;
}

auto placed() -> GFX::Viewport {
  return ROOM::placed(*::name == '\0' ? ROOM::Box{} : ROOM::GET::window());
}

const Flag filed = FACE::offer(
  FACE::Page{
    .name = ::PAGE,
    .layout = ::PAGE,
    .rank = FACE::CHOOSER,
    .place = ::placed,
    .under = NATIVE::flush});

}  // namespace

void PHOTO::VIEWS::CHOOSER::raise(
  STRING::Hot whose, const Ask &ask, const RAISED::Control &) {
  if (*::name != '\0') ::answered("");
  MENU::lower();
  RAISED::close();
  ::answers.erase(whose);
  HEARING::lend(::polled);
  ::name = whose;
  RAISED::hang(::hung, RAISED::Control{}, RAISED::CENTRE);
  NATIVE::open(::MODES[ask.mode], begun(ask).c_str(), ask.ending.c_str());
  if (!NATIVE::GET::active()) return;
  ::laid();
  static_cast<void>(named(GUI::GET::document(::SOURCE)));
}

auto PHOTO::VIEWS::CHOOSER::taken(STRING::Hot whose, String &path) -> Flag {
  const auto answer = ::answers.extract(whose);
  if (answer.empty()) return false;
  path = answer.mapped();
  return true;
}

auto PHOTO::VIEWS::CHOOSER::GET::standing() -> STRING::Hot { return ::name; }
