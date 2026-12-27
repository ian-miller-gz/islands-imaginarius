// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../history.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "history", GO = "history go <n>";
constexpr STRING::Hot TOLD = "Prints the states of the picture by their acts";
constexpr Whole COUNT = 3, PLACE = 2;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const HISTORY::History &history = DOCUMENTS::GET::document(front).history;
  const Whole count = HISTORY::steps(history);
  String said = std::format("history {} of {}:", history.done, count - 1);
  for (Whole place = 0; place < count; ++place) {
    const HISTORY::Step step = HISTORY::step(history, place);
    const String act = place == 0 ? "opened" : step.act;
    said += step.now ? std::format(" [{}]", act) : " " + act;
  }
  session.print(said);
}

void gone(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const Vector<String> &said = session.arguments;
  const Whole count = HISTORY::steps(DOCUMENTS::GET::document(front).history);
  const Whole place = said.size() == ::COUNT
                        ? STRING::number<Whole>(said[::PLACE], count)
                        : count;
  if (place >= count) return COMMANDS::refused(session, ::GO);
  if (VIEWS::STEPS::GET::standing())
    return COMMANDS::refused(session, "the picture is not free");
  static_cast<void>(VIEWS::STEPS::walk(place));
  ::told(session);
}

const Flag offered = COMMANDS::offer({::NAME, "", ::TOLD, ::told}) &&
                     COMMANDS::offer({::NAME, "go", ::GO, ::gone});

}  // namespace
