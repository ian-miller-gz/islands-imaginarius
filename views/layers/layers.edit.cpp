// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "layers.lines.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
using LAYERS::Act;

struct Owed {
  Whole document = 0;
  Act act;
};
Vector<Owed> owed;

void soon(Whole document, const Act &act) {
  if (::owed.empty() && DOCUMENTS::ready(document)) return act();
  ::owed.push_back({document, act});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::settle() {
  while (!::owed.empty()) {
    const Owed first = ::owed.front();
    const Flag stands = DOCUMENTS::GET::stands(first.document);
    if (stands && !DOCUMENTS::ready(first.document)) return;
    ::owed.erase(::owed.begin());
    if (stands) first.act();
  }
}

auto PHOTO::VIEWS::LAYERS::waits() -> Flag { return !::owed.empty(); }

auto PHOTO::VIEWS::LAYERS::act(Whole document, const Act &act) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  if (!PIECE::GET::idle(document)) return false;
  ::soon(document, act);
  return true;
}

auto PHOTO::VIEWS::LAYERS::edit(Whole document, const Maker &maker) -> Flag {
  return act(document, [document, maker] {
    static_cast<void>(
      DOCUMENTS::apply(document, maker(DOCUMENTS::GET::picture(document))));
  });
}

auto PHOTO::VIEWS::LAYERS::change(
  Whole document, Whole layer,
  const std::function<void(PICTURE::Facts &facts)> &change) -> Flag {
  return edit(document, [layer, change](const PICTURE::Picture &picture) {
    PICTURE::Facts facts = PICTURE::layer(picture, layer).facts;
    change(facts);
    return PICTURE::STACK::changed(picture, {{layer, std::move(facts)}});
  });
}

auto PHOTO::VIEWS::LAYERS::altered(
  const PICTURE::Picture &picture, const Changer &change)
  -> Vector<PICTURE::STACK::Change> {
  Vector<Whole> layers = picture.chosen;
  layers.push_back(picture.aimed);
  Vector<PICTURE::STACK::Change> changes;
  for (const Whole number : layers) {
    changes.push_back({number, PICTURE::layer(picture, number).facts});
    change(changes.back().facts);
  }
  return changes;
}

void PHOTO::VIEWS::LAYERS::aim(Whole document, Whole layer) {
  choose(document, layer, {}, PICTURE::BODY);
}

void PHOTO::VIEWS::LAYERS::choose(
  Whole document, Whole aimed, const Vector<Whole> &chosen,
  PICTURE::Face face) {
  if (!DOCUMENTS::GET::stands(document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (
    picture.aimed == aimed && picture.chosen == chosen && picture.face == face)
    return;
  ::soon(document, [document, aimed, chosen, face] {
    DOCUMENTS::choose(document, aimed, chosen, face);
  });
}
