// SPDX-License-Identifier: AGPL-3.0-or-later
#include "history.named.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot ROWS[] = {"act.laid",     "act.stacked", "act.framed",
                                "act.selected", "act.pieced",  "act.swatched",
                                "act.gridded",  "act.noted"};
static_assert(std::size(::ROWS) == PICTURE::NOTED + 1);

}  // namespace

auto PHOTO::HISTORY::steps(const History &history) -> Whole {
  return history.entries.size() + 1;
}

auto PHOTO::HISTORY::step(const History &history, Whole place) -> Step {
  const Flag stands = place <= history.done, now = place == history.done;
  if (place == 0 || place > history.entries.size())
    return {.stands = stands, .now = now};
  const PICTURE::Edit &edit = history.entries[place - 1].edit;
  return {named(edit), edit.kind, stands, now};
}

auto PHOTO::HISTORY::named(PICTURE::Kind kind) -> STRING::Hot {
  return ::ROWS[kind];
}

auto PHOTO::HISTORY::named(const PICTURE::Edit &edit) -> String {
  return edit.act.empty() ? String(named(edit.kind)) : edit.act;
}
