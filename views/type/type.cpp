// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../session.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SLOT = 14;

void acted(Whole field) {
  const std::string_view id = TYPING::sheet(true).fields[field].id;
  if (id == "cancel") TYPING::end(false);
  if (id == "apply") TYPING::end(true);
}

auto made(Flag standing) -> ROSTER::Tool {
  return {
    .name = TYPING::NAME,
    .key = {.area = "Tools", .act = "Type", .chord = {.code = Whole('T')}},
    .slot = ::SLOT,
    .options = &TYPING::sheet(standing),
    .got = TYPING::got,
    .set = TYPING::set,
    .act = ::acted};
}

void changed(STRING::Hot, STRING::Hot to) {
  if (std::string_view(to) == TYPING::NAME) return TYPING::seek();
  TYPING::end(true);
}

auto undone() -> Flag {
  if (!TYPING::stands()) return false;
  if (TYPING::undo(TYPING::act().edit)) TYPING::refresh();
  return true;
}

auto redone() -> Flag {
  if (!TYPING::stands()) return false;
  if (TYPING::redo(TYPING::act().edit)) TYPING::refresh();
  return true;
}

auto escaped() -> Flag {
  if (!TYPING::stands()) return false;
  TYPING::end(true);
  return true;
}

void closed(Whole document) {
  if (document == TYPING::act().document) TYPING::forget();
}

const Flag filed =
  ROSTER::offer(TYPING::tool(false)) &&
  ROSTER::offer(ROSTER::Hearer{TYPING::NAME, ::changed}) &&
  DOCUMENTS::offer({.name = TYPING::NAME, .closed = ::closed}) &&
  STEPS::offer(
    STEPS::Step{
      .name = "letters",
      .rank = STEPS::ACT,
      .escape = ::escaped,
      .stands = [] { return TYPING::act().document != 0; },
      .undo = ::undone,
      .redo = ::redone,
      .redoable = [] { return !TYPING::act().edit.next.empty(); },
      .undoable = [] { return !TYPING::act().edit.past.empty(); }});

}  // namespace

auto PHOTO::VIEWS::TYPING::tool(Flag standing) -> const ROSTER::Tool& {
  static const ROSTER::Tool plain = ::made(false), borrowed = ::made(true);
  return standing ? borrowed : plain;
}

auto PHOTO::VIEWS::TYPING::act() -> Act& {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::TYPING::stands() -> Flag {
  return act().document != 0 && !act().ending;
}
