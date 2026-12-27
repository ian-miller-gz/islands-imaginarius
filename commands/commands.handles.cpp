// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace HANDLES = PHOTO::VIEWS::HANDLES;

constexpr STRING::Hot NAME = "handles";
constexpr STRING::Hot SHOW =
  "handles show <middle x> <middle y> <w> <h> <angle>";
constexpr Whole FIRST = 2, COUNT = 5;

HANDLES::Shown shown;
Whole document = 0;

void show(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::FIRST + ::COUNT)
    return COMMANDS::refused(session, ::SHOW);
  const auto number = [&](Whole at) {
    return double(STRING::number<Integer>(said[::FIRST + at]));
  };
  const PICTURE::Size size{Whole(number(2)), Whole(number(3))};
  const TOOLS::HANDLES::Numbers numbers{
    .x = number(0), .y = number(1), .angle = number(4)};
  ::shown = {
    .box = TOOLS::HANDLES::boxed(numbers, size),
    .middle = true,
    .veil = true,
    .lines = HANDLES::THIRDS};
  ::document = SESSION::DOCUMENTS::GET::front();
}

const Flag filed =
  COMMANDS::offer({::NAME, "show", ::SHOW, ::show}) &&
  COMMANDS::offer(
    {::NAME, "hide", "Takes the box away",
     [](SHELL::Session &) { ::document = 0; }}) &&
  VIEWS::offer(Turn{.name = "handles.shown", .stage = TURN, .turn = [] {
                      if (::document != 0) HANDLES::show(::document, ::shown);
                    }});

}  // namespace
