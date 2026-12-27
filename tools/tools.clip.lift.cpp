// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "tools.clip.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

namespace {
constexpr STRING::Hot COPIED = "act.layer.via.copy", CUT = "act.layer.via.cut";
}  // namespace

auto PHOTO::TOOLS::CLIP::lifted(
  const Picture &picture, const Clip &clip, Flag cut) -> Edit {
  const Facts &facts = layer(picture, picture.aimed).facts;
  Layer made = layered(clip, clip.from, picture);
  made.facts.opacity = facts.opacity;
  made.facts.fill = facts.fill;
  made.facts.blend = facts.blend;
  const Picture source = cut ? cleared(picture).after : picture;
  Edit added = STACK::added(source, made);
  if (none(added)) return edit(STACKED, picture, picture);
  Picture after = std::move(added.after);
  after.layers[place(after, made.number)].facts.clipped = facts.clipped;
  after.selection = nullptr;
  return edit(STACKED, picture, std::move(after), cut ? ::CUT : ::COPIED);
}
