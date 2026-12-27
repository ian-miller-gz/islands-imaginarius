// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../views.selection.layer.hpp"
#include "layers.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::Press;
using TOOLS::SELECT::Join;
namespace SELECT = TOOLS::SELECT;

auto wants(const Press &press) -> Flag {
  return (press.cell == LAYERS::THUMB || press.cell == LAYERS::VEIL) &&
         press.control && press.closed && !press.travelled;
}

void turned(const Press &press) {
  const Join other = press.alt     ? SELECT::SUBTRACT
                     : press.shift ? SELECT::ADD
                                   : SELECT::NEW;
  LAYERS::MASK::load(
    press.document, press.layer,
    press.cell == LAYERS::VEIL ? PICTURE::MASK : PICTURE::BODY,
    press.alt && press.shift ? SELECT::INTERSECT : other);
}

const Flag filed =
  LAYERS::offer({.name = "photo", .wants = ::wants, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::LAYERS::MASK::load(
  Whole document, Whole layer, PICTURE::Face face, Join join) {
  static_cast<void>(act(document, [document, layer, face, join] {
    const PICTURE::Picture &picture =
      SESSION::DOCUMENTS::GET::picture(document);
    if (face == PICTURE::MASK)
      SELECTION::load(document, layer, SELECTION::MASK, join);
    else if (PICTURE::layer(picture, layer).form != PICTURE::ADJUSTMENT)
      SELECTION::load(document, layer, SELECTION::PIXELS, join);
  }));
}
