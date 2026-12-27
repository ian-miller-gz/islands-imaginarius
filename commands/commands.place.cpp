// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "place", USE = "place <path>...";

void stated(SHELL::Session &session) {
  const Whole count = SESSION::PLACE::GET::working();
  session.print(
    std::format("place {} {}", count == 0 ? "rests" : "works", count));
}

void placed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole front = DOCUMENTS::GET::front();
  if (said.size() < 2) return ::stated(session);
  if (front == 0) return COMMANDS::refused(session, "no picture");
  VIEWS::PLACE::lay(front, {said.begin() + 1, said.end()});
}

const Flag offered = COMMANDS::offer({::NAME, "", ::USE, ::placed});

}  // namespace
