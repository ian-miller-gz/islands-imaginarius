// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU = "type", ALIGN = "align", SMOOTH = "smooth";

auto rule() -> PICTURE::Rule {
  const PICTURE::Rule rule = VECTOR::GET::rule();
  return rule && rule->name == TYPING::NAME ? rule : nullptr;
}

auto able() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  return front != 0 && ::rule() && PIECE::GET::idle(front);
}

auto stated(STRING::Hot id, Float value) -> Flag {
  const PICTURE::Rule now = ::rule();
  return now && RECIPE::VECTOR::number(*now, id) == value;
}

void changed(STRING::Hot id, Float value) {
  const PICTURE::Rule now = ::rule();
  const Whole front = DOCUMENTS::GET::front();
  if (!now || ::stated(id, value)) return;
  const PICTURE::Rule made =
    id == ::ALIGN
      ? RECIPE::LETTERS::aligned(now, FONTS::Align(Whole(value)))
      : RECIPE::VECTOR::with(now, id, {value});
  if (VECTOR::change(front, made) == VECTOR::OPEN)
    VECTOR::land("act.type.changed");
}

template <Whole WAY>
auto row(STRING::Hot id) -> MENU::Row {
  return {
    .menu = ::MENU,
    .id = id,
    .rank = 110 + WAY * 10,
    .act = [] { ::changed(::ALIGN, Float(WAY)); },
    .able = ::able,
    .ticked = [] { return ::stated(::ALIGN, Float(WAY)); }};
}

void edited() {
  const Whole front = DOCUMENTS::GET::front();
  static_cast<void>(TYPING::open(front, DOCUMENTS::GET::picture(front).aimed));
}

const Flag filed =
  MENU::offer(
    MENU::Row{
      .menu = ::MENU,
      .id = "type.edit",
      .rank = 10,
      .act = ::edited,
      .able = ::able}) &&
  MENU::offer(::row<FONTS::LEFT>("type.left")) &&
  MENU::offer(::row<FONTS::CENTRE>("type.centre")) &&
  MENU::offer(::row<FONTS::RIGHT>("type.right")) &&
  MENU::offer(
    MENU::Row{
      .menu = ::MENU,
      .id = "type.smooth",
      .rank = 210,
      .act = [] { ::changed(::SMOOTH, ::stated(::SMOOTH, 1) ? 0 : 1); },
      .able = ::able,
      .ticked = [] { return ::stated(::SMOOTH, 1); }});

}  // namespace
