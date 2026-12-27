// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.frame.hpp"

namespace {
constexpr STRING::Hot LAID[] = {
  "act.size", "act.rotate", "act.image.across", "act.image.down",
  "act.crop.turned"};
}  // namespace

auto PHOTO::PICTURE::FRAME::cut(const Edit &edit) -> Flag {
  return edit.kind == FRAMED &&
         std::ranges::none_of(
           ::LAID, [&edit](STRING::Hot act) { return edit.act == act; });
}
