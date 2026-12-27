// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot WHOLE = "fill whole <blend> <opacity> [keep]";
constexpr Whole X = 2, Y = 3, COUNT = 4;

void whole(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::COUNT) return COMMANDS::refused(session, ::WHOLE);
  const Whole blend = STRING::number<Whole>(said[::X]);
  if (blend >= ROWS::modes().size())
    return COMMANDS::refused(session, ::WHOLE);
  FILL::lay(
    DOCUMENTS::GET::front(),
    {.colour = SESSION::COLOURS::GET::first(),
     .way = {PICTURE::Blend(blend), STRING::number<Whole>(said[::Y])},
     .keep = said.size() > ::COUNT});
}

const Flag filed = COMMANDS::offer({"fill", "whole", ::WHOLE, ::whole});

}  // namespace
