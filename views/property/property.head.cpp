// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot TITLE = "property.title", SAID = "property.said";
constexpr STRING::Hot MARK = "property.mark", NOTHING = "property.none";
constexpr Float SIZE = 14.0f, MARKED = 36.0f, BARE = 12.0f, TOP = 8.0f;
constexpr Float SIDES = 56.0f;

void titled(GUI::Handle page, const PROPERTY::Head &head) {
  const Flag marked = !head.mark.empty();
  const Float x = marked ? ::MARKED : ::BARE;
  const Float room = PROPERTY::stands().wide - x - ::SIDES;
  GUI::set(page, ::MARK, GUI::Visibility{marked});
  if (marked) GUI::set(page, ::MARK, GUI::Image{head.mark});
  GUI::set(page, ::TITLE, GUI::Position{x, ::TOP});
  GUI::set(page, ::TITLE, GUI::Text{ROOM::cut(head.title, ::SIZE, room)});
}

}  // namespace

void PHOTO::VIEWS::PROPERTY::head(GUI::Handle page) {
  const Case *held = stands().held;
  if (held == nullptr) {
    ::titled(page, {.title = PHOTO::TEXT::get(::NOTHING)});
    return void(GUI::set(page, ::SAID, GUI::Visibility{false}));
  }
  const PICTURE::Picture &picture = seen();
  ::titled(page, held->head(picture));
  GUI::set(page, ::SAID, GUI::Visibility{held->said != nullptr});
  if (held->said != nullptr)
    GUI::set(page, ::SAID, GUI::Text{held->said(picture)});
}
