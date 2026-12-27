// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

void reverted(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (!SESSION::REVERT::GET::able(front))
    return COMMANDS::refused(session, "nothing to revert");
  SESSION::REVERT::ask(front);
}

void doubled(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  FILES::twin(front);
}

const Flag offered =
  COMMANDS::offer({"file", "revert", "Brings the file back", ::reverted}) &&
  COMMANDS::offer({"file", "duplicate", "Opens a copy", ::doubled}) &&
  COMMANDS::offer({"file", "closeall", "Closes all", [](SHELL::Session &) {
                     LEAVING::close(DOCUMENTS::GET::all());
                   }});

}  // namespace
