// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../text.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "gradient";
constexpr STRING::Hot TOLD = "gradient [<x> <y> <x> <y>]";
constexpr STRING::Hot CHOSEN = "gradient ready <0 to 7>";
constexpr Whole PULLED = 5, WANTED = 3, PLACE = 2;
constexpr Float MIDDLE = 0.5f;

void told(SHELL::Session &session) {
  const auto &[ends, stands, frames, seconds] = GRADIENT::GET::told();
  const GRADIENT::Choice &now = GRADIENT::GET::choice();
  session.print(
    std::format(
      "gradient {} from {:.1f},{:.1f} to {:.1f},{:.1f} whose {} own {} "
      "frames {} seconds {:.4f}",
      stands ? "stands" : "rests", ends.ax, ends.ay, ends.bx, ends.by,
      Whole(now.whose), RAMP::written(now.own), frames, seconds));
}

void pulled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::told(session);
  if (said.size() != ::PULLED) return COMMANDS::refused(session, ::TOLD);
  const auto placed = [&](Whole at) {
    return VIEWPORT::Point{
      Float(STRING::number<Integer>(said[at])) + ::MIDDLE,
      Float(STRING::number<Integer>(said[at + 1])) + ::MIDDLE};
  };
  ROSTER::take(GRADIENT::NAME);
  if (!PRESS::feed({placed(1), placed(3)}, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

void chosen(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole at =
    said.size() == ::WANTED ? STRING::number<Whole>(said[::PLACE]) : NONE;
  if (at >= RAMP::ready().size()) return COMMANDS::refused(session, ::CHOSEN);
  const auto &[name, whose, ramp] = RAMP::ready()[at];
  GRADIENT::Choice now = GRADIENT::GET::choice();
  now.whose = whose;
  if (whose == RAMP::OWN) now.own = ramp;
  GRADIENT::choose(now);
  session.print(PHOTO::TEXT::get(String(name) + ".hint"));
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::pulled}) &&
                   COMMANDS::offer({::NAME, "ready", ::CHOSEN, ::chosen});

}  // namespace
