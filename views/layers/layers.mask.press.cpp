// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::Press;

auto wants(const Press &press) -> Flag {
  if (press.cell != LAYERS::VEIL || press.control) return false;
  if (!press.closed || press.travelled) return false;
  return press.shift || (press.alt && press.seam == NONE);
}

void turned(const Press &press) {
  const Whole document = press.document, layer = press.layer;
  if (!press.alt) return LAYERS::MASK::turn(document, layer);
  const LENS::Kind kind = press.shift ? LENS::FILM : LENS::GREY;
  static_cast<void>(LAYERS::act(document, [document, layer, kind] {
    if (SESSION::DOCUMENTS::GET::picture(document).aimed != layer)
      SESSION::DOCUMENTS::choose(document, layer, {}, PICTURE::MASK);
    LAYERS::MASK::look(document, kind);
  }));
}

const Flag filed =
  LAYERS::offer({.name = "mask", .wants = ::wants, .turn = ::turned});

}  // namespace
