// SPDX-License-Identifier: AGPL-3.0-or-later
#include "property.pull.hpp"

#include "../../text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PROPERTY::Stands;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 30;
constexpr STRING::Hot LAYOUT = "property";

Stands made;

auto wished() -> Stands {
  const Whole front = DOCUMENTS::GET::front();
  Stands one = {
    .wide = ROOM::GET::plan().column.w,
    .told = PHOTO::TEXT::GET::generation(),
    .turn = FACE::GET::turns()};
  if (front == 0) return one;
  const PICTURE::Picture &picture = PROPERTY::seen();
  one.held = PROPERTY::found(picture);
  if (one.held != nullptr && one.held->sheet != nullptr)
    one.sheet = one.held->sheet(picture);
  return one;
}

void turned() {
  if (!DOCK::GET::shown(PROPERTY::NAME)) return PROPERTY::drop();
  PROPERTY::renew();
  const GUI::Handle page = FACE::GET::page(PROPERTY::NAME);
  if (page == GUI::NONE) return;
  PROPERTY::pull(page);
  PROPERTY::foot(page);
  PROPERTY::head(page);
  PROPERTY::sides(page);
}

void under(GFX::Pass &pass) {
  if (::made.sheet == nullptr) return;
  VALUES::lay(
    pass, PROPERTY::NAME, *::made.sheet, PROPERTY::standing(),
    DOCK::GET::seat(PROPERTY::NAME));
}

auto wanted() -> Float {
  PROPERTY::renew();
  return ::made.deep;
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = PROPERTY::NAME,
      .stage = TURN,
      .rank = ::RANK,
      .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = PROPERTY::NAME,
      .layout = ::LAYOUT,
      .rank = FACE::PANEL,
      .under = ::under,
      .panel = "properties.panel",
      .seat = DOCK::GET::seat}) &&
  DOCK::offer(
    DOCK::Panel{
      .name = PROPERTY::NAME,
      .page = PROPERTY::NAME,
      .title = "dock.properties",
      .group = DOCK::PROPERTIES,
      .rank = 0,
      .wanted = ::wanted,
      .body = "properties.body"});

}  // namespace

auto PHOTO::VIEWS::PROPERTY::stands() -> const Stands & { return ::made; }

void PHOTO::VIEWS::PROPERTY::renew() {
  Stands one = ::wished();
  if (
    one.held == ::made.held && one.sheet == ::made.sheet &&
    one.wide == ::made.wide && one.told == ::made.told &&
    one.turn == ::made.turn)
    return;
  one.deep = deep(one);
  one.text = page(one);
  const Flag other = one.text != ::made.text || one.turn != ::made.turn;
  const Flag seats = one.sheet != ::made.sheet || one.held != ::made.held;
  ::made = one;
  if (seats) PROPERTY::seat();
  if (other) FACE::give(NAME, {one.text.begin(), one.text.end()});
}
