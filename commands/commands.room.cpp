// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "room";
constexpr STRING::Hot TOLD = "room [bare | mode <0 to 2> | side <width>]";

struct Part {
  STRING::Hot name = "";
  ROOM::Box ROOM::Plan::*box = nullptr;
};
constexpr Part PARTS[] = {
  {"words", &ROOM::Plan::words},   {"find", &ROOM::Plan::find},
  {"doors", &ROOM::Plan::doors},   {"options", &ROOM::Plan::options},
  {"strip", &ROOM::Plan::strip},   {"regions", &ROOM::Plan::regions},
  {"column", &ROOM::Plan::column}, {"foot", &ROOM::Plan::foot}};

void stated(SHELL::Session &session) {
  const ROOM::Plan &plan = ROOM::GET::plan();
  const auto &[bare, mode, column] = ROOM::GET::kept();
  String said = std::format(
    "room bare {} mode {} side {:.0f} strips {}", bare ? "yes" : "no", mode,
    column, plan.strips);
  for (const auto &[name, box] : ::PARTS) {
    const auto &[x, y, w, h] = plan.*box;
    said += std::format(" {} {:.0f},{:.0f},{:.0f},{:.0f}", name, x, y, w, h);
  }
  session.print(said);
}

void moded(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 3) return COMMANDS::refused(session, ::TOLD);
  ROOM::turn(STRING::number<Whole>(said[2], ROOM::NORMAL));
}

void sided(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < 3) return COMMANDS::refused(session, ::TOLD);
  ROOM::widen(STRING::number<Float>(said[2], 0.0f));
}

void bared(SHELL::Session &) { ROOM::hide(!ROOM::GET::kept().bare); }

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::stated}) &&
                   COMMANDS::offer({::NAME, "bare", ::TOLD, ::bared}) &&
                   COMMANDS::offer({::NAME, "mode", ::TOLD, ::moded}) &&
                   COMMANDS::offer({::NAME, "side", ::TOLD, ::sided});

}  // namespace
