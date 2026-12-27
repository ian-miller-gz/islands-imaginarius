// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "../tools.hpp"
#include "align.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace POSE = TOOLS::POSE;

auto taken(const Picture &picture, Whole layer) -> Picture {
  Picture alone = picture;
  alone.aimed = layer;
  alone.chosen.clear();
  alone.face = BODY;
  alone.selection = nullptr;
  return alone;
}

}  // namespace

auto PHOTO::ALIGN::shifted(
  const Picture &picture, const Vector<Shift> &shifts, const String &act,
  const WORK::Share &share) -> Edit {
  Picture after = picture;
  for (const auto &[layer, by] : shifts) {
    const Picture alone = ::taken(after, layer);
    const POSE::Held held = POSE::held(alone, {{alone}}, {}, share);
    after.layers =
      POSE::landed(held, POSE::moved(held, by), act, share).after.layers;
  }
  return edit(LAID, picture, std::move(after), act);
}
