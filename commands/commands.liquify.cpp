// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "liquify", NONE = "liquify does not stand";
constexpr STRING::Hot WAY =
  "liquify way <warp | reconstruct | twirl | pucker | bloat | push | freeze | "
  "thaw>";
constexpr STRING::Hot PULL = "liquify pull <x> <y> <x> <y>";
constexpr STRING::Hot HOLD = "liquify hold <x> <y> <seconds>";
constexpr std::array<STRING::Hot, 8> WAYS = {
  "warp", "reconstruct", "twirl", "pucker", "bloat", "push", "freeze", "thaw"};

void raised(SHELL::Session &) {
  LIQUIFY::raise(SESSION::DOCUMENTS::GET::front());
}

void taken(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  for (Whole at = 0; at < ::WAYS.size(); ++at)
    if (said.size() == 3 && said[2] == ::WAYS[at])
      return LIQUIFY::take(TOOLS::LIQUIFY::Way(at));
  COMMANDS::refused(session, ::WAY);
}

auto numbers(const SHELL::Session &session, Whole count) -> Vector<Float> {
  const Vector<String> &said = session.arguments;
  if (said.size() != count + 2) return {};
  Vector<Float> made;
  for (Whole at = 2; at < said.size(); ++at) {
    const auto one = SESSION::VALUES::held(said[at], -20000.0f, 20000.0f);
    if (!one) return {};
    made.push_back(*one);
  }
  return made;
}

void pulled(SHELL::Session &session) {
  const Vector<Float> at = ::numbers(session, 4);
  if (at.empty()) return COMMANDS::refused(session, ::PULL);
  if (!LIQUIFY::GET::standing()) return COMMANDS::refused(session, ::NONE);
  LIQUIFY::pull({at[0], at[1]}, {at[2], at[3]}, 0);
}

void rested(SHELL::Session &session) {
  const Vector<Float> at = ::numbers(session, 3);
  if (at.empty()) return COMMANDS::refused(session, ::HOLD);
  if (!LIQUIFY::GET::standing()) return COMMANDS::refused(session, ::NONE);
  LIQUIFY::pull({at[0], at[1]}, {at[0], at[1]}, std::clamp(at[2], 0.0f, 9.0f));
}

void told(SHELL::Session &session) {
  if (!LIQUIFY::GET::standing()) return session.print("liquify none");
  session.print(
    std::format(
      "liquify strokes {} undone {} way {} size {:g} digest {:x}",
      LIQUIFY::GET::net().past.size(), LIQUIFY::GET::net().future.size(),
      ::WAYS[Whole(OWN::value(::NAME, "way"))], OWN::value(::NAME, "size"),
      PICTURE::digest(LIQUIFY::GET::shown())));
}

template <auto (*ACT)()->Flag>
void ended(SHELL::Session &session) {
  if (!ACT()) COMMANDS::refused(session, ::NONE);
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints the strokes that stand", ::told}) &&
  COMMANDS::offer({::NAME, "open", "Begins on the layer in hand", ::raised}) &&
  COMMANDS::offer({::NAME, "way", ::WAY, ::taken}) &&
  COMMANDS::offer({::NAME, "pull", ::PULL, ::pulled}) &&
  COMMANDS::offer({::NAME, "hold", ::HOLD, ::rested}) &&
  COMMANDS::offer({::NAME, "apply", "Lands it", ::ended<LIQUIFY::apply>}) &&
  COMMANDS::offer(
    {::NAME, "cancel", "Leaves all as it was", ::ended<LIQUIFY::cancel>});

}  // namespace
