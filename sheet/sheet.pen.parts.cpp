// SPDX-License-Identifier: AGPL-3.0-or-later
#include <numeric>

#include "sheet.pen.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr STRING::Hot CELL = " style=paper size=14 pad=4 resting=";
constexpr STRING::Hot FLAG =
  " style=paper size=16 pad=6 graphic=true steps=1 least=0 most=1";
constexpr STRING::Hot BAR = " style=slider graphic=bar least=0 most=1";
constexpr STRING::Hot BOTH = " style=slider.both graphic=bar least=0 most=1";
constexpr STRING::Hot OVER = " style=slider.clear graphic=bar least=0 most=1";
constexpr STRING::Hot FILL = ".bar.fill style=slider.fill";
constexpr STRING::Hot THUMB = ".bar.thumb style=knob";
constexpr STRING::Hot ZERO = ".bar.zero style=hairline";

void grounded(
  Pen &pen, const Field &field, const String &id, const Box &bar) {
  node(
    pen, "image " + id + ".bar.ground frame=" + field.ground + ":0,0",
    {bar.x, bar.y + 3, bar.w, bar.h - 6});
  node(pen, "dial " + id + ".bar" + ::OVER, bar);
  node(pen, "panel " + id + ::THUMB, {bar.x, bar.y, 4, bar.h});
}

}  // namespace

void PHOTO::SHEET::slider(
  Pen &pen, const Field &field, const String &id, const Box &at) {
  const Box bar{at.x, at.y + 6, at.w, 16};
  if (*field.ground != '\0') return ::grounded(pen, field, id, bar);
  if (!spans(field)) return node(pen, "dial " + id + ".bar" + ::BAR, bar);
  const Float zero = bar.x + bar.w * along(field, 0);
  node(pen, "dial " + id + ".bar" + ::BOTH, bar);
  node(pen, "panel " + id + ::FILL, {zero, bar.y + 1, 0, bar.h - 2});
  node(pen, "panel " + id + ::ZERO, {zero, bar.y, 1, bar.h});
}

void PHOTO::SHEET::number(Pen &pen, const Field &field, const Box &at) {
  const Float value = field.rests.empty() ? field.resting : field.rests[0];
  node(
    pen, "dial " + id(pen, field) + ::CELL + written(field, value),
    {at.x, at.y + 2, cell(pen, field), 24});
}

void PHOTO::SHEET::tick(Pen &pen, const String &id, const Box &at) {
  node(pen, "dial " + id + ::FLAG, {at.x, at.y + 3, 22, 22});
}

void PHOTO::SHEET::listed(Pen &pen, const Field &field, const Box &at) {
  const String own = id(pen, field);
  node(pen, "button " + own + " style=paper", {at.x, at.y + 2, at.w, 24});
  node(
    pen, "label " + own + ".value style=ink size=14", {8, 5, at.w - 28, 16}, "",
    true);
  node(
    pen, "label " + own + ".more style=muted size=14", {at.w - 16, 5, 12, 16},
    "▾", true);
}

void PHOTO::SHEET::framed(Pen &pen, const String &id, const Box &at) {
  node(pen, "panel " + id + ".frame style=frame", at);
}

void PHOTO::SHEET::words(
  Pen &pen, const Field &field, const Box &at, Float room) {
  const Vector<Float> wides = shares(pen, field, room);
  const Float whole = std::accumulate(wides.begin(), wides.end(), 0.0f);
  framed(pen, id(pen, field), {at.x, at.y + 2, whole, 24});
  Float x = at.x;
  for (Whole one = 0; one < wides.size(); ++one) {
    const String own = id(pen, field) + "." + field.words[one];
    node(
      pen, "button " + own + " style=word size=14",
      {x, at.y + 2, wides[one], 24}, word(pen.sheet, field, one, pen.text));
    hint(pen, own, hinted(pen, field.id, field.words[one]));
    x += wides[one];
  }
}

void PHOTO::SHEET::marks(Pen &pen, const Field &field, const Box &at) {
  const Float whole = at.w * Float(field.words.size() - 1) + MARK;
  framed(pen, id(pen, field), {at.x, at.y + 2, whole, 24});
  Float x = at.x;
  for (const String one : field.words) {
    const String own = id(pen, field) + "." + one;
    node(pen, "button " + own + " style=word", {x, at.y + 2, MARK, 24});
    node(
      pen, "image " + own + ".mark style=ink frame=mark." + one + ":0,0",
      {6, 4, 16, 16}, "", true);
    hint(pen, own, hinted(pen, field.id, one));
    x += at.w;
  }
}
