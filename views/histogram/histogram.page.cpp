// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "histogram.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float FACTS = 34.0f, LINE = 16.0f, WIDE = 240.0f;
constexpr STRING::Hot TOP =
  "style=styles.gui\n\n"
  "panel tones.panel style=clear clip=true x=0 y=0 w={0:g} h=200\n"
  "  panel tones.body style=clear x=0 y=0 w={0:g} h={1:g}\n";
constexpr STRING::Hot FACT =
  "    label histogram.fact.{0} style=muted size=12 x={1:g} y={2:g} w=68 h=16\n"
  "    label histogram.number.{0} style=ink size=12 x={3:g} y={2:g} w={4:g} "
  "h=16\n";
constexpr STRING::Hot TIP =
  "panel tip style=clear visible=false z=19 anchor=northwest x=0 y=0 w=280 "
  "h=24\n"
  "  label tip.label style=clear size=14 x=8 y=4 w=264 h=16 wrap=60\n";
constexpr Float NAMES[] = {12.0f, 124.0f}, NUMBERS[] = {76.0f, 170.0f};
constexpr Float ROOMS[] = {46.0f, 66.0f};

auto sheeted(Float wide) -> Float {
  return SHEET::tall(HISTOGRAM::sheet(), {.wide = wide}, VIEWS::TEXT::said);
}

}  // namespace

auto PHOTO::VIEWS::HISTOGRAM::deep() -> Float {
  return ::sheeted(ROOM::GET::plan().column.w) + ::FACTS;
}

auto PHOTO::VIEWS::HISTOGRAM::page(Float wide) -> String {
  const Float top = ::sheeted(wide);
  String made = std::format(::TOP, wide, top + ::FACTS);
  made += SHEET::nested(
    SHEET::page(sheet(), {.wide = wide}, VIEWS::TEXT::said), 0.0f, 0.0f, 4);
  for (Whole one = 0; one < 4; ++one) {
    const Whole side = one % 2;
    made += std::format(
      ::FACT, one, ::NAMES[side], top + ::LINE * Float(one / 2),
      ::NUMBERS[side], ::ROOMS[side]);
  }
  return made + ::TIP;
}
