// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "../views.marked.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::STACK::Change;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HOLD = LAYERS::HOLD;

Whole asked = 0;
Flag tried = false;

auto blended(const PICTURE::Picture &picture, Whole way) -> Vector<Change> {
  Vector<Change> changes = LAYERS::altered(
    picture,
    [way](PICTURE::Facts &facts) { facts.blend = PICTURE::Blend(way); });
  if (way == PICTURE::PASS)
    std::erase_if(changes, [&picture](const Change &one) {
      return PICTURE::layer(picture, one.layer).form != PICTURE::GROUP;
    });
  return changes;
}

auto ways(const PICTURE::Layer &layer) -> Whole {
  return layer.form == PICTURE::GROUP ? COMPOSITE::MODES : COMPOSITE::MODES - 1;
}

void raised(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Layer &aimed = PICTURE::layer(picture, picture.aimed);
  Vector<MENU::Item> items;
  Whole group = 0;
  for (Whole blend = 0; blend < ::ways(aimed); ++blend) {
    const COMPOSITE::Mode &mode = COMPOSITE::modes()[blend];
    items.push_back(
      {.text = PHOTO::TEXT::get(mode.name),
       .ticked = blend == aimed.facts.blend,
       .begins = mode.group != group});
    group = mode.group;
  }
  ::asked = document;
  MENU::raise(LAYERS::BLEND, items, {LAYERS::PAGE, LAYERS::BLEND});
}

void shown(Whole front) {
  const Flag stands = MENU::GET::standing() == std::string_view(LAYERS::BLEND);
  const Whole way = stands ? MENU::GET::marked() : NONE;
  if (::tried && (!stands || front != ::asked)) {
    static_cast<void>(HOLD::drop());
    ::tried = false;
  }
  if (!stands || front != ::asked || (way == NONE && !::tried)) return;
  ::tried = ::tried || HOLD::take(front);
  if (!::tried) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  HOLD::show(way == NONE ? Vector<Change>{} : ::blended(picture, way));
}

}  // namespace

void PHOTO::VIEWS::LAYERS::blends() {
  const Whole front = DOCUMENTS::GET::front();
  if (GUI::GET::clicked(GET::page(), BLEND) && front != 0) ::raised(front);
  ::shown(front);
  const Whole taken = MENU::taken(BLEND);
  if (front == ::asked) blend(taken);
}

void PHOTO::VIEWS::LAYERS::blend(Whole way) {
  if (way >= GET::ways()) return;
  static_cast<void>(
    edit(DOCUMENTS::GET::front(), [way](const PICTURE::Picture &picture) {
      return PICTURE::STACK::changed(picture, ::blended(picture, way));
    }));
}

auto PHOTO::VIEWS::LAYERS::GET::ways() -> Whole {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return 0;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  return ::ways(PICTURE::layer(picture, picture.aimed));
}
