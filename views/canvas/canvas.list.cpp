// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "canvas.menus.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole MOST = 12;

struct Named {
  Whole document = 0;
  Vector<Whole> layers;
};
Named named;

auto under(PICTURE::Picture picture, PICTURE::Cell at) -> Vector<Whole> {
  Vector<Whole> found;
  while (found.size() < ::MOST) {
    const Whole layer = COMPOSITE::under(picture, at);
    if (layer == 0) break;
    found.push_back(layer);
    std::ranges::find(picture.layers, layer, &PICTURE::Layer::number)
      ->facts.shown = false;
  }
  return found;
}

}  // namespace

void PHOTO::VIEWS::CANVAS::MENUS::list(
  const PRESS::Pull &pull, const RAISED::Control &at) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(pull.document);
  ::named = {pull.document, ::under(picture, VIEWPORT::cell(pull.from))};
  Vector<MENU::Item> items;
  for (const Whole layer : ::named.layers)
    items.push_back(
      {.text = PICTURE::layer(picture, layer).facts.name,
       .ticked = layer == picture.aimed});
  MENU::raise(LAYERS, items, at);
}

void PHOTO::VIEWS::CANVAS::MENUS::turn() {
  const Whole item = MENU::taken(LAYERS);
  if (item >= ::named.layers.size()) return;
  if (DOCUMENTS::GET::front() == ::named.document)
    DOCUMENTS::aim(::named.document, ::named.layers[item]);
}
