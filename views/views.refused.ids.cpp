// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "views.refused.hpp"

namespace {

constexpr STRING::Hot IDS[] = {
  "note.bare",      "note.bare.group", "note.busy",       "note.colourless",
  "note.empty",     "note.emptied",    "note.faint",      "note.few",
  "note.folder",    "note.full",       "note.hidden",     "note.least",
  "note.lettered",  "note.limit",      "note.locked",     "note.made",
  "note.nothing",   "note.nowhere",    "note.outside",    "note.over",
  "note.past",      "note.rasterize",  "note.same",       "note.source",
  "note.trim",      "note.undrawn",    "note.unmatched",  "note.unread",
  "note.unselected", "note.filled",    "file.absent",     "file.unread",
  "file.unwritable",
  "file.room",      "file.broken",     "file.imageless",  "file.damaged",
  "file.newer",     "file.large",
  "find.bare",      "find.idle"};

}  // namespace

auto PHOTO::VIEWS::REFUSED::suits(const String &id) -> Flag {
  return std::ranges::find(::IDS, id) != std::end(::IDS);
}
