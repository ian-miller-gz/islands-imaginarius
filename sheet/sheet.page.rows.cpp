// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sheet.pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Whole LONGEST = 14;
constexpr Float CLEAR = 6;
constexpr Float TITLED = 24, SQUARE = 192, FULL = 255;
constexpr Float COLUMN = 240;
constexpr Float LARGEST = 288;
constexpr STRING::Hot GRAPH = " style=canvas";
constexpr STRING::Hot ROAMS = " clip=true roam=false";

auto side(const Pen &pen, Float own) -> Float {
  const Float more = std::max(pen.frame.wide - ::COLUMN, 0.0f);
  return std::max(own, std::min(own + more, ::LARGEST));
}

void boarded(Pen &pen, const Field &field) {
  const Flag curve = field.kind == CURVE;
  const Float own = field.deep > 0 ? field.deep : ::SQUARE;
  const Float deep = curve ? ::side(pen, own) : own;
  const Float wide = pen.frame.wide - AIR * 2;
  const String name = id(pen, field);
  node(
    pen, "graph " + name + ::GRAPH + ::ROAMS,
    {(pen.frame.wide - wide) / 2, pen.y + GAP, wide, deep});
  hint(pen, name, hinted(pen, field.id));
  pen.y += deep + GAP * 2;
}

void pointed(Pen &pen, const Field &field) {
  const Float half = std::floor(pen.frame.wide / 2) - AIR;
  Float x = AIR;
  for (const STRING::Hot end : {".input", ".output"}) {
    const String own = String(field.id) + end;
    const Field one{.id = own.c_str(), .most = ::FULL};
    const String said = shown(pen, one);
    const Float most = half - cell(pen, one) - ::CLEAR;
    const Float room = std::min(Float(signs(said)) * SIGN, most);
    label(pen, id(pen, one) + ".name", said, {x, pen.y, room, ROW});
    number(pen, one, {x + room + ::CLEAR, pen.y, 0, ROW});
    hint(pen, id(pen, one), hinted(pen, one.id));
    x += half;
  }
  pen.y += ROW;
}

}  // namespace

auto PHOTO::SHEET::beside(const Pen &pen) -> Float {
  Float made = BESIDE;
  for (const Field &field : pen.sheet.fields) {
    if (field.kind == TICK || field.kind == ACT) continue;
    const Whole count = signs(name(pen.sheet, field, pen.text));
    if (count <= ::LONGEST)
      made = std::max(made, AIR + Float(count) * SIGN + ::CLEAR);
  }
  return made;
}

auto PHOTO::SHEET::titled(
  Pen &pen, const Field &field, const String &name, Flag alone) -> Float {
  const Float full = pen.frame.wide - AIR * 2;
  if (name.empty()) return AIR;
  const Flag apart = alone || signs(name) > ::LONGEST;
  label(
    pen, id(pen, field) + ".name", name,
    {AIR, pen.y, apart ? full : pen.beside - AIR - GAP, ROW});
  if (!apart) return pen.beside;
  pen.y += ::TITLED;
  return AIR;
}

void PHOTO::SHEET::acts(Pen &pen, Float deep) {
  Float x = AIR;
  for (const Field &field : pen.sheet.fields)
    if (field.kind == ACT) x += act(pen, field, {x, pen.y, 0, deep}) + GAP;
}

void PHOTO::SHEET::rows(Pen &pen) {
  Flag acting = false;
  for (const Field &field : pen.sheet.fields) {
    acting = acting || field.kind == ACT;
    if (field.kind == BOARD || field.kind == CURVE) ::boarded(pen, field);
    if (field.kind == CURVE) ::pointed(pen, field);
    row(pen, field);
  }
  if (!acting || pen.frame.foot) return;
  pen.y += GAP;
  acts(pen, 24);
  pen.y += ROW;
}
