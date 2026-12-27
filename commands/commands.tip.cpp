// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "tip", PULL = "pull";
constexpr STRING::Hot TOLD = "tip pull [<across> <down>]";
constexpr Whole ACROSS = 2, DOWN = 3;

void pulled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == ::ACROSS) return SIZING::feed({});
  if (said.size() != ::DOWN + 1) return COMMANDS::refused(session, ::TOLD);
  SIZING::feed(
    VIEWPORT::Point{
      STRING::number<Float>(said[::ACROSS]),
      STRING::number<Float>(said[::DOWN])});
}

const Flag filed = COMMANDS::offer({::NAME, ::PULL, ::TOLD, ::pulled});

}  // namespace
