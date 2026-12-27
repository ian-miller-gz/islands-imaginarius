// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Mask;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "wand", REGION = "region", EVERY = "every";
constexpr STRING::Hot TOLD = "wand [region | every <x> <y>]";
constexpr STRING::Hot TOLERANCE = "wand tolerance <0 to 255>";
constexpr STRING::Hot SAMPLE = "wand sample <1, 3, 5, 11 or 31>";
constexpr Whole X = 2, Y = 3, COUNT = 4, NUMBER = 2;
constexpr Float MIDDLE = 0.5f;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const TOOLS::FILL::Choice &choice = WAND::GET::choice();
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  const PICTURE::Selection &standing = document.picture.selection;
  const Mask mask =
    standing ? PICTURE::bits(*standing) : Mask{document.picture.size, {}};
  session.print(
    std::format(
      "wand {} tolerance {} sample {} {} {} pixels {} edits {} digest {:08x} "
      "working {}",
      choice.every ? ::EVERY : ::REGION, choice.tolerance, choice.sample,
      choice.smooth ? "smooth" : "hard", choice.shown ? "shown" : "aimed",
      PICTURE::count(mask), document.history.count, PICTURE::digest(mask),
      WAND::GET::working(front) ? "yes" : "no"));
}

void worked(SHELL::Session &session) {
  const auto &[frames, seconds] = WAND::GET::told();
  session.print(
    std::format(
      "wand work {} frames {} seconds {:.4f}",
      WAND::GET::working(DOCUMENTS::GET::front()) ? "stands" : "rests", frames,
      seconds));
}

template <Flag ALL>
void pressed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::TOLD);
  ROSTER::take(WAND::NAME);
  WAND::Choice choice = WAND::GET::choice();
  choice.every = ALL;
  WAND::choose(choice);
  const VIEWPORT::Point at{
    Float(STRING::number<Integer>(said[::X])) + ::MIDDLE,
    Float(STRING::number<Integer>(said[::Y])) + ::MIDDLE};
  if (!PRESS::feed({at}, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

template <Whole WAND::Choice::*NUMBERED>
void numbered(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::NUMBER + 1) return COMMANDS::refused(session, ::TOLD);
  WAND::Choice choice = WAND::GET::choice();
  choice.*NUMBERED = STRING::number<Whole>(said[::NUMBER]);
  WAND::choose(choice);
}

template <TOOLS::WAND::Way WAY>
void liked(SHELL::Session &) {
  WAND::like(DOCUMENTS::GET::front(), WAY);
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::told}) &&
  COMMANDS::offer({::NAME, ::REGION, ::TOLD, ::pressed<false>}) &&
  COMMANDS::offer({::NAME, ::EVERY, ::TOLD, ::pressed<true>}) &&
  COMMANDS::offer(
    {::NAME, "tolerance", ::TOLERANCE, ::numbered<&WAND::Choice::tolerance>}) &&
  COMMANDS::offer(
    {::NAME, "sample", ::SAMPLE, ::numbered<&WAND::Choice::sample>}) &&
  COMMANDS::offer(
    {::NAME, "grow", "Takes in what adjoins and is alike",
     ::liked<TOOLS::WAND::GROW>}) &&
  COMMANDS::offer(
    {::NAME, "similar", "Takes in all that is alike",
     ::liked<TOOLS::WAND::SIMILAR>}) &&
  COMMANDS::offer({::NAME, "work", "Prints how long a search took", ::worked});

}  // namespace
