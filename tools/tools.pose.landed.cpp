// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto kind(const TOOLS::POSE::Held &held) -> Kind {
  if (held.taking == TOOLS::POSE::OUTLINE) return SELECTED;
  if (held.taking != TOOLS::POSE::LAYERS) return PIECED;
  return held.copy ? STACKED : LAID;
}

auto halved(const TOOLS::POSE::Held &held, const WORK::Share &share)
  -> TOOLS::POSE::Held {
  TOOLS::POSE::Held made = held;
  const Picture full = held.body.pictures.front();
  COMPOSITE::follow(made.body, full, COMPOSITE::HALVES, share);
  return made;
}

}  // namespace

auto PHOTO::TOOLS::POSE::landed(
  const Held &held, const Lie &lie, const String &act, const WORK::Share &share)
  -> Edit {
  Picture after =
    lie.by ? whole(held, lie, share) : whole(::halved(held, share), lie, share);
  if (held.taking == LAYERS) redrawn(after, held.layers, lie, share);
  return edit(::kind(held), held.before, std::move(after), act);
}
