// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../composite.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "fade", TOLD = "fade <opacity> [<mode>]";
constexpr Whole OPACITY = 1, MODE = 2;

auto mode(const String &word) -> Whole {
  const auto &modes = COMPOSITE::modes();
  const auto at = std::ranges::find(
    modes, "blend." + word,
    [](const COMPOSITE::Mode &one) { return String(one.name); });
  const Whole found = Whole(at - modes.begin());
  return found < PICTURE::PASS ? found : NONE;
}

void faded(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::OPACITY) return COMMANDS::refused(session, ::TOLD);
  const Whole mode = said.size() > ::MODE ? ::mode(said[::MODE]) : 0;
  if (mode == NONE)
    return COMMANDS::refused(session, "no mode " + said[::MODE]);
  if (String(FORM::GET::standing()) != ::NAME) FORM::raise(::NAME);
  if (String(FORM::GET::standing()) != ::NAME)
    return COMMANDS::refused(session, "there is nothing to fade");
  static_cast<void>(
    FORM::HAND::give("opacity", STRING::number<Float>(said[::OPACITY])));
  static_cast<void>(FORM::HAND::give("mode", Float(mode)));
  FORM::HAND::apply();
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::faded});

}  // namespace
