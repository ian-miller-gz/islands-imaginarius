// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot AREA = "View", MENU_OF = "view";
constexpr STRING::Hot EXTRAS = "Extras", RULED = "Rulers", GUIDED = "Guides";

auto able() -> Flag { return PRESS::GET::shown(SPLIT::GET::focus()); }

auto any() -> Flag {
  return !DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).guides.empty();
}

auto extras() -> Flag {
  RULERS::extras(!RULERS::GET::extras());
  return true;
}

auto ruled() -> Flag {
  RULERS::show(!RULERS::GET::shown());
  return true;
}

auto guided() -> Flag {
  RULERS::guide(!RULERS::GET::guides());
  return true;
}

void cleared() {
  RULERS::land(DOCUMENTS::GET::front(), {}, "act.guides.clear");
}

template <auto ACT>
void acted() {
  static_cast<void>(ACT());
}

auto row(STRING::Hot act, Char sign) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign), .control = true}};
}

const HEARING::Act KEYED[] = {
  {::row(::EXTRAS, 'H'), ::extras},
  {::row(::RULED, 'R'), ::ruled},
  {::row(::GUIDED, ';'), ::guided}};

const MENU::Row ROWS[] = {
  {::MENU_OF, "view.extras", 110, ::acted<::extras>, ::able,
   RULERS::GET::extras, ::EXTRAS},
  {::MENU_OF, "view.rulers", 120, ::acted<::ruled>, ::able, RULERS::GET::shown,
   ::RULED},
  {::MENU_OF, "view.guides", 140, ::acted<::guided>, ::able,
   RULERS::GET::guides, ::GUIDED},
  {::MENU_OF, "view.guides.clear", 220, ::cleared, ::any}};

const Flag filed =
  std::ranges::all_of(
    ::KEYED, [](const HEARING::Act &act) { return HEARING::offer(act); }) &&
  std::ranges::all_of(
    ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
