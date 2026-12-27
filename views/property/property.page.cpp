// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PROPERTY::Stands;

constexpr Float HEAD = 32.0f, LINE = 28.0f, FOOT = 32.0f, PITCH = 32.0f;
constexpr Float WEST = 8.0f, EAST = 8.0f;
constexpr STRING::Hot TOP =
  "style=styles.gui\n\n"
  "panel properties.panel style=clear clip=true x=0 y=0 w={0:g} h=200\n"
  "  panel properties.body style=clear x=0 y=0 w={0:g} h={1:g}\n"
  "    image property.mark style=ink visible=false frame=mark.adjust:0,0 "
  "x=12 y=8 w=16 h=16\n"
  "    label property.title style=ink size=14 x=36 y=8 w={2:g} h=16\n"
  "    label property.said style=muted size=13 x=12 y=36 w={2:g} h=16\n"
  "    button property.own style=entry visible=false anchor=northeast x=-36 "
  "y=4 w=24 h=24\n"
  "      image property.own.mark style=ink frame=mark.adjust:0,0 x=4 y=4 w=16 "
  "h=16\n"
  "    label property.own.hint visible=false\n"
  "    button property.veil style=entry visible=false anchor=northeast x=-10 "
  "y=4 w=24 h=24\n"
  "      image property.veil.mark style=ink frame=mark.mask:0,0 x=4 y=4 w=16 "
  "h=16\n"
  "    label property.veil.hint visible=false\n";
constexpr STRING::Hot PINNED =
  "  panel property.foot style=sheet z=2 anchor=southwest x=1 y=0 w={:g} h={:g}\n";
constexpr STRING::Hot BUTTON =
  "    button property.{0} style=entry anchor=south{1} x={2:g} y=-4 w=28 "
  "h=24\n"
  "      image property.{0}.mark style=ink frame=mark.{3}:0,0 x=6 y=4 w=16 "
  "h=16\n"
  "    label property.{0}.hint visible=false\n";
constexpr STRING::Hot TIP =
  "panel tip style=clear visible=false z=19 anchor=northwest x=0 y=0 w=280 "
  "h=24\n"
  "  label tip.label style=clear size=14 x=8 y=4 w=264 h=16 wrap=60\n";

struct Button {
  STRING::Hot name = "", mark = "";
};
constexpr Button BUTTONS[] = {
  {"clip", "clip"}, {"eye", "eye"}, {"reset", "reset"}, {"delete", "delete"}};

auto footed(const Stands &one) -> Flag {
  return one.held != nullptr && one.held->footed;
}

auto first(const Stands &one) -> Float {
  const Flag said = one.held == nullptr || one.held->said != nullptr;
  return said ? ::HEAD + ::LINE : ::HEAD;
}

auto feet(Float wide) -> String {
  String made = std::format(::PINNED, wide - 2.0f, ::FOOT);
  Float x = ::WEST;
  for (const auto &[name, mark] : ::BUTTONS) {
    const Flag last = &name == &std::rbegin(::BUTTONS)->name;
    made += std::format(
      ::BUTTON, name, last ? "east" : "west", last ? -::EAST : x, mark);
    x += ::PITCH;
  }
  return made;
}

}  // namespace

auto PHOTO::VIEWS::PROPERTY::deep(const Stands &one) -> Float {
  Float deep = ::first(one);
  if (one.sheet != nullptr)
    deep += SHEET::tall(*one.sheet, {.wide = one.wide}, VIEWS::TEXT::said);
  return ::footed(one) ? deep + ::FOOT : deep;
}

auto PHOTO::VIEWS::PROPERTY::page(const Stands &one) -> String {
  String made = std::format(::TOP, one.wide, deep(one), one.wide - 48.0f);
  if (one.sheet != nullptr)
    made += SHEET::nested(
      SHEET::page(*one.sheet, {.wide = one.wide}, VIEWS::TEXT::said), 0.0f,
      ::first(one), 4);
  if (::footed(one)) made += ::feet(one.wide);
  return made + ::TIP;
}
