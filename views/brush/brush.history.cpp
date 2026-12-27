// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "brush.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Picture;

auto holds(const Picture &state, const Picture &now) -> Flag {
  const Whole at = PICTURE::place(state, now.aimed);
  if (at == NONE || state.size != now.size) return false;
  if (now.face == PICTURE::MASK) return state.layers[at].mask != nullptr;
  return !PICTURE::barred(state, now.aimed).made;
}

}  // namespace

auto PHOTO::VIEWS::BRUSH::past(const STROKE::Press &press) -> TOOLS::Source {
  const auto &entries =
    SESSION::DOCUMENTS::GET::document(press.document).history.entries;
  const auto found =
    std::ranges::find_if(entries, [&](const HISTORY::Entry &one) {
      return ::holds(one.edit.before, press.picture);
    });
  if (found == entries.end()) return nullptr;
  Picture state = found->edit.before;
  state.aimed = press.picture.aimed;
  state.face = press.picture.face;
  return [state = std::move(state)](Whole tile, const PICTURE::Tile &) {
    return PICTURE::target(state, tile);
  };
}
