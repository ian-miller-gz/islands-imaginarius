// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "adjust.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole ACROSS = 2;
constexpr Float EDGE = 4.0f, PITCH = 26.0f, NAMED = 30.0f, EAST = 8.0f;
constexpr Float LARGE = 13.0f, SMALL = 12.0f, ROOMY = 300.0f;
constexpr STRING::Hot TOP =
  "style=styles.gui\n\n"
  "panel adjustments.panel style=clear clip=true x=0 y=0 w={0:g} h=200\n"
  "  panel adjustments.body style=clear x=0 y=0 w={0:g} h={1:g}\n";
constexpr STRING::Hot TILE =
  "    button adjust.{0} style=entry x={1:g} y={2:g} w={3:g} h=24\n"
  "      image adjust.{0}.mark style=ink frame={4}:0,0 x=8 y=4 w=16 h=16\n"
  "      label adjust.{0}.name style=ink size={6:g} x=30 y=5 w={5:g} h=16\n";
constexpr STRING::Hot TIP =
  "panel tip style=clear visible=false z=19 anchor=northwest x=0 y=0 w=280 "
  "h=24\n"
  "  label tip.label style=clear size=14 x=8 y=4 w=264 h=16 wrap=60\n";

auto across(Float wide) -> Float {
  return (wide - ::EDGE * 2.0f) / Float(::ACROSS);
}

auto size(Float wide) -> Float { return wide < ::ROOMY ? ::SMALL : ::LARGE; }

auto named(const RECIPE::Row &row, Float size, Float room) -> String {
  const String whole = PHOTO::TEXT::get(row.sheet.title);
  if (ROOM::wide(whole, size) <= room) return whole;
  const String brief = String("adjust.") + row.sheet.name;
  const Flag known = PHOTO::TEXT::stated(brief);
  return ROOM::cut(known ? PHOTO::TEXT::get(brief) : whole, size, room);
}

}  // namespace

auto PHOTO::VIEWS::TILES::deep() -> Float {
  const Whole count = ADJUST::listed().size();
  return Float((count + ::ACROSS - 1) / ::ACROSS) * ::PITCH + ::EDGE;
}

auto PHOTO::VIEWS::TILES::page(Float wide) -> String {
  const Vector<const RECIPE::Row *> rows = ADJUST::listed();
  const Float room = ::across(wide);
  String made = std::format(::TOP, wide, deep());
  for (Whole at = 0; at < rows.size(); ++at)
    made += std::format(
      ::TILE, at, ::EDGE + Float(at % ::ACROSS) * room,
      4.0f + Float(at / ::ACROSS) * ::PITCH, room,
      LAYERS::mark(rows[at]->sheet.name), room - ::NAMED, ::size(wide));
  return made + ::TIP;
}

void PHOTO::VIEWS::TILES::write(GUI::Handle page, Float wide) {
  const Vector<const RECIPE::Row *> rows = ADJUST::listed();
  const Float room = ::across(wide) - ::NAMED - ::EAST;
  for (Whole at = 0; at < rows.size(); ++at) {
    const String id = std::format("adjust.{}", at);
    const String full = PHOTO::TEXT::get(rows[at]->sheet.title);
    const String shown = ::named(*rows[at], ::size(wide), room);
    GUI::set(page, (id + ".name").c_str(), GUI::Text{shown});
    GUI::TIP::note(page, id.c_str(), shown == full ? "" : full);
  }
}
