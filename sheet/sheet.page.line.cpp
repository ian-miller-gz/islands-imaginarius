// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Float TOP = 2, AFTER = 6, BAR = 56, LIST = 120, SWATCH = 40;

void named(Pen &pen, const Field &field, const String &name) {
  if (name.empty()) return;
  const Float wide = Float(signs(name)) * SIGN;
  label(pen, id(pen, field) + ".name", name, {pen.x, ::TOP, wide, ROW});
  pen.x += wide + ::AFTER;
}

void numbered(Pen &pen, const Field &field) {
  const String own = id(pen, field), said = hinted(pen, field.id);
  ::named(pen, field, shown(pen, field));
  if (pen.frame.bars) {
    slider(pen, field, own, {pen.x, ::TOP, ::BAR, ROW});
    hint(pen, own + ".bar", said);
    pen.x += ::BAR + GAP;
  }
  number(pen, field, {pen.x, ::TOP, 0, ROW});
  hint(pen, own, said);
  pen.x += cell(pen, field);
}

void ticked(Pen &pen, const Field &field) {
  const String own = id(pen, field), said = shown(pen, field);
  const Float wide = Float(signs(said)) * SIGN;
  tick(pen, own, {pen.x, ::TOP, 0, ROW});
  label(pen, own + ".name", said, {pen.x + 28, ::TOP, wide, ROW});
  hint(pen, own, hinted(pen, field.id));
  pen.x += 28 + wide;
}

void chosen(Pen &pen, const Field &field) {
  if (field.words.size() < (pen.frame.brief ? BRIEF : LISTED)) {
    words(pen, field, {pen.x, ::TOP, 0, ROW}, 0);
    for (const Float one : shares(pen, field, 0)) pen.x += one;
    return;
  }
  ::named(pen, field, name(pen.sheet, field, pen.text));
  const Float wide = field.words.size() < LISTED ? closest(pen, field) : ::LIST;
  listed(pen, field, {pen.x, ::TOP, wide, ROW});
  hint(pen, id(pen, field), hinted(pen, field.id));
  pen.x += wide;
}

void coloured(Pen &pen, const Field &field) {
  const Flag plain = field.kind == COLOUR;
  if (plain) ::named(pen, field, shown(pen, field));
  const Box at{pen.x, ::TOP, plain ? ::SWATCH : ::LIST, ROW};
  plain ? swatch(pen, field, at) : ramp(pen, field, at);
  hint(pen, id(pen, field), hinted(pen, field.id));
  pen.x += at.w;
}

void laid(Pen &pen, const Field &field) {
  switch (field.kind) {
    case NUMBER:
      return ::numbered(pen, field);
    case TICK:
      return ::ticked(pen, field);
    case PAGES:
    case CHOICE:
      return ::chosen(pen, field);
    case MARKS:
      marks(pen, field, {pen.x, ::TOP, MARK, ROW});
      return void(pen.x += MARK * Float(field.words.size()));
    case COLOUR:
    case RAMP:
      return ::coloured(pen, field);
    case CELL:
      listed(pen, field, {pen.x, ::TOP, field.most, ROW});
      hint(pen, id(pen, field), hinted(pen, field.id));
      pen.x += field.most;
      return;
    case ACT:
      return void(pen.x += act(pen, field, {pen.x, ::TOP + 2, 0, 24}));
    default:
      return;
  }
}

}  // namespace

void PHOTO::SHEET::line(Pen &pen) {
  Flag marked = false;
  for (const Field &field : pen.sheet.fields) {
    if (field.kind == BOARD || field.kind == CURVE) continue;
    const Flag last = marked;
    marked = field.kind == ACT && !field.words.empty();
    if (!(last && marked)) spaced(pen, field);
    ::laid(pen, field);
  }
}
