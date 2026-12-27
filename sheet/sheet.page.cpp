// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "sheet.pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr STRING::Hot HEAD =
  "style=styles.gui\n\n"
  "panel {} style=clear x=0 y=0 w={:g} h={:g}\n";
constexpr STRING::Hot TIP =
  "panel tip style=clear visible=false z=19 anchor=northwest x=0 y=0 w=280 "
  "h=24\n"
  "  label tip.label style=clear size=14 x=8 y=4 w=264 h=16 wrap=60\n";
constexpr Float LINE = 32, HEADED = 32, DEEP = 28;

void button(Pen &pen, const String &id, const String &style, const Box &at) {
  const String said = stated(pen.text, {id, id + ".name"});
  node(
    pen, "button " + id + " style=" + style + " size=14", at,
    said.empty() ? id : said);
  hint(pen, id, stated(pen.text, {id + ".hint"}));
}

auto filled(const Sheet &sheet, const Frame &frame, const Text &text) -> Pen {
  Pen pen{.sheet = sheet, .frame = frame, .text = text};
  if (frame.line) {
    line(pen);
    pen.y = ::LINE;
    return pen;
  }
  if (frame.foot || frame.headed) pen.y = ::HEADED;
  pen.beside = beside(pen);
  rows(pen);
  if (frame.foot) foot(pen);
  pen.x = frame.wide;
  return pen;
}

}  // namespace

void PHOTO::SHEET::foot(Pen &pen) {
  const String own = "form.preview";
  const Float end = pen.frame.wide - AIR;
  const String said = stated(pen.text, {own + ".name"});
  pen.y += GAP;
  tick(pen, own, {AIR, pen.y, 0, ROW});
  label(pen, own + ".name", said.empty() ? own : said, {42, pen.y, 110, ROW});
  hint(pen, own, stated(pen.text, {own + ".hint"}));
  ::button(
    pen, "form.reset", "place", {end - BUTTON, pen.y + 2, BUTTON, 24});
  pen.y += ROW + 8;
  acts(pen, ::DEEP);
  ::button(
    pen, "form.cancel", "place",
    {end - BUTTON * 2 - APART, pen.y, BUTTON, ::DEEP});
  ::button(
    pen, "form.apply", "call", {end - BUTTON, pen.y, BUTTON, ::DEEP});
  pen.y += ::DEEP + AIR;
}

auto PHOTO::SHEET::page(
  const Sheet &sheet, const Frame &frame, const Text &text) -> String {
  const Pen pen = ::filled(sheet, frame, text);
  return std::format(::HEAD, sheet.name, pen.x, pen.y) + pen.made + ::TIP;
}

auto PHOTO::SHEET::deep(const Sheet &sheet, const Text &text) -> Float {
  return ::filled(sheet, {}, text).y;
}

auto PHOTO::SHEET::wide(const Sheet &sheet, Flag bars, const Text &text)
  -> Float {
  return ::filled(sheet, {.wide = 0, .line = true, .bars = bars}, text).x;
}

auto PHOTO::SHEET::tall(
  const Sheet &sheet, const Frame &frame, const Text &text) -> Float {
  return ::filled(sheet, frame, text).y;
}
