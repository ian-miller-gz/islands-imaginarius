// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr STRING::Hot READINGS[] = {"nearest", "bilinear", "bicubic"};

auto front(SHELL::Session &session) -> Whole {
  const Whole one = DOCUMENTS::GET::front();
  if (one == 0) COMMANDS::refused(session, "no picture");
  if (one != 0 && FRAMING::GET::working())
    COMMANDS::refused(session, "another is under way");
  return FRAMING::GET::working() ? 0 : one;
}

void sized(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole document = ::front(session);
  if (document == 0) return;
  if (said.size() < 4)
    return COMMANDS::refused(session, "resize to <w> <h> [how] [dots]");
  const PICTURE::Size to{
    STRING::number<Whole>(said[2]), STRING::number<Whole>(said[3])};
  if (!PICTURE::fits(to)) return COMMANDS::refused(session, "no such size");
  const String how = said.size() > 4 ? said[4] : "bicubic";
  FRAMES::Want want{
    to, FRAMES::scaled(DOCUMENTS::GET::picture(document).size, to)};
  for (Whole one = 0; one < 3; ++one)
    if (how == ::READINGS[one]) want.reading = PICTURE::Reading(one);
  if (said.size() > 5) want.dots = STRING::number<Float>(said[5]);
  FRAMING::ask(document, want, "act.size");
}

void turned(SHELL::Session &session) {
  const Whole document = ::front(session);
  if (document == 0) return;
  if (session.arguments.size() < 3)
    return COMMANDS::refused(session, "resize turn <degrees>");
  const double degrees = STRING::number<Float>(session.arguments[2]);
  FRAMING::ask(
    document, FRAMES::turned(DOCUMENTS::GET::picture(document).size, degrees),
    "act.rotate");
}

template <Flag DOWN>
void flipped(SHELL::Session &session) {
  if (const Whole document = ::front(session); document != 0)
    FRAMING::ask(
      document, FRAMES::flipped(DOCUMENTS::GET::picture(document).size, DOWN),
      DOWN ? "act.image.down" : "act.image.across");
}

void trimmed(SHELL::Session &session) {
  if (const Whole document = ::front(session); document != 0)
    FRAMING::trim(document);
}

void told(SHELL::Session &session) {
  const auto
    &[size, cell, layers, aimed, next, selection, piece, palette, chosen, face,
      guides, saved, dots, level] =
      DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
  session.print(
    std::format(
      "resize {} size {}x{} dots {} note {}",
      FRAMING::GET::working() ? "stands" : "rests", size.w, size.h, dots,
      FOOT::GET::note()));
}

const Flag filed =
  COMMANDS::offer({"resize", "", "Prints the picture's size", ::told}) &&
  COMMANDS::offer({"resize", "to", "Another size: <w> <h> [how]", ::sized}) &&
  COMMANDS::offer({"resize", "turn", "Turns by <degrees>", ::turned}) &&
  COMMANDS::offer({"resize", "across", "Flips it", ::flipped<false>}) &&
  COMMANDS::offer({"resize", "down", "Flips it", ::flipped<true>}) &&
  COMMANDS::offer({"resize", "trim", "Cuts the even rim", ::trimmed});

}  // namespace
