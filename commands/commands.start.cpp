// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

void stated(SHELL::Session &session) {
  const Vector<String> rows = START::GET::rows();
  session.print(
    std::format(
      "start stands {} rows {} sample {}", START::GET::stands() ? "yes" : "no",
      rows.size(), START::GET::making() ? "making" : "rests"));
  for (const String &row : rows) session.print(row);
}

const Flag offered =
  COMMANDS::offer({"start", "", "Prints the start screen", ::stated}) &&
  COMMANDS::offer(
    {"sample", "", "Opens the sample picture",
     [](SHELL::Session &) { START::sample(); }});

}  // namespace
