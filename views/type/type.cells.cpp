// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.fonts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace LETTERS = RECIPE::LETTERS;

constexpr STRING::Hot FONT = "type.font", STYLE = "type.style";
constexpr Float SIZE = 14.0f, AROUND = 28.0f;

auto styles() -> Vector<FONTS::Face> {
  const String family = TYPING::word(*TYPING::current(), LETTERS::FAMILY);
  Vector<FONTS::Face> found;
  std::ranges::copy_if(
    FONTS::book()->faces, std::back_inserter(found),
    [&](const FONTS::Face &face) { return face.family == family; });
  return found;
}

void raised(STRING::Hot page, STRING::Hot id) {
  const String now = TYPING::word(*TYPING::current(), LETTERS::STYLE);
  Vector<MENU::Item> items;
  for (const FONTS::Face &face : ::styles())
    items.push_back({.text = face.style, .ticked = face.style == now});
  if (!items.empty()) MENU::raise(::STYLE, items, {page, id});
}

auto turned(STRING::Hot page, STRING::Hot id, LETTERS::Word word) -> Flag {
  const GUI::Handle document = FACE::GET::page(page);
  const Float room = GUI::GET::extent(document, id).w - ::AROUND;
  const String said = TYPING::word(*TYPING::current(), word);
  GUI::set(
    document, (String(id) + ".value").c_str(),
    GUI::Text{ROOM::cut(said, ::SIZE, room)});
  return FACE::GET::over() == document && GUI::GET::clicked(document, id);
}

auto fonts(STRING::Hot page, STRING::Hot id, VALUES::Standing &)
  -> VALUES::Told {
  TYPING::seek();
  if (::turned(page, id, LETTERS::FAMILY))
    RAISED::raise(TYPING::LIST::NAME, {page, id});
  return VALUES::STILL;
}

auto slopes(STRING::Hot page, STRING::Hot id, VALUES::Standing &)
  -> VALUES::Told {
  if (::turned(page, id, LETTERS::STYLE)) ::raised(page, id);
  const Vector<FONTS::Face> all = ::styles();
  const Whole taken = MENU::taken(::STYLE);
  if (taken < all.size()) TYPING::face(all[taken]);
  return VALUES::STILL;
}

const Flag filed = VALUES::offer(VALUES::Board{::FONT, ::fonts}) &&
                   VALUES::offer(VALUES::Board{::STYLE, ::slopes});

}  // namespace
