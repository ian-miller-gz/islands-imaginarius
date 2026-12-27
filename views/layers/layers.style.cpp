// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::Press;

String seat;

auto wants(const Press &press) -> Flag {
  return press.cell == LAYERS::EFFECT && press.closed && !press.travelled;
}

void turned(const Press &press) {
  const Whole document = press.document, layer = press.layer;
  const Whole place =
    press.line - GUI::GET::first(LAYERS::GET::page(), LAYERS::LIST);
  static_cast<void>(LAYERS::act(document, [document, layer, place] {
    if (SESSION::DOCUMENTS::GET::picture(document).aimed != layer)
      SESSION::DOCUMENTS::choose(document, layer, {}, PICTURE::BODY);
    ::seat = LAYERS::GET::seat(place) + ".effect";
    MENU::raise(STYLE::MENU, {LAYERS::PAGE, ::seat.c_str()});
  }));
}

const Flag filed =
  LAYERS::offer({.name = "style", .wants = ::wants, .turn = ::turned});

}  // namespace
