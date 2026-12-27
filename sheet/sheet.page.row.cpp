// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "sheet.pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Float PITCH = 27;

void numbered(Pen &pen, const Field &field) {
  titled(pen, field, shown(pen, field), false);
  const Float from = pen.beside;
  const Float at = pen.frame.wide - AIR - cell(pen, field);
  const String own = id(pen, field), said = hinted(pen, field.id);
  slider(pen, field, own, {from, pen.y, at - 8 - from, ROW});
  hint(pen, own + ".bar", said);
  number(pen, field, {at, pen.y, 0, ROW});
  hint(pen, own, said);
}

void ticked(Pen &pen, const Field &field) {
  const String own = id(pen, field);
  tick(pen, own, {AIR, pen.y, 0, ROW});
  label(
    pen, own + ".name", shown(pen, field),
    {42, pen.y, pen.frame.wide - 54, ROW});
  hint(pen, own, hinted(pen, field.id));
}

void chosen(Pen &pen, const Field &field) {
  const Float end = pen.frame.wide - AIR;
  const Flag cells = field.words.size() >= LISTED;
  Float need = 0;
  for (const Float one : shares(pen, field, 0)) need += one;
  const Flag wide = !cells && need > end - pen.beside;
  const String said = name(pen.sheet, field, pen.text);
  const Float from =
    titled(pen, field, wide && field.kind == PAGES ? "" : said, wide);
  if (cells)
    listed(pen, field, {from, pen.y, end - from, ROW});
  else
    words(pen, field, {from, pen.y, 0, ROW}, end - from);
  if (cells) hint(pen, id(pen, field), hinted(pen, field.id));
}

void marked(Pen &pen, const Field &field) {
  const Float need = Float(field.words.size()) * MARK;
  const Float from = titled(
    pen, field, name(pen.sheet, field, pen.text),
    need > pen.frame.wide - AIR - pen.beside);
  const Flag tight = need > pen.frame.wide - AIR * 2;
  marks(pen, field, {from, pen.y, tight ? ::PITCH : MARK, ROW});
}

void coloured(Pen &pen, const Field &field) {
  const Float from = titled(pen, field, shown(pen, field), false);
  if (field.kind == COLOUR)
    swatch(pen, field, {from, pen.y, 40, ROW});
  else
    ramp(pen, field, {from, pen.y, pen.frame.wide - AIR - from, ROW});
  hint(pen, id(pen, field), hinted(pen, field.id));
}

void celled(Pen &pen, const Field &field) {
  const Float from = titled(pen, field, shown(pen, field), false);
  listed(pen, field, {from, pen.y, pen.frame.wide - AIR - from, ROW});
  hint(pen, id(pen, field), hinted(pen, field.id));
}

}  // namespace

void PHOTO::SHEET::row(Pen &pen, const Field &field) {
  switch (field.kind) {
    case NUMBER:
      ::numbered(pen, field);
      break;
    case TICK:
      ::ticked(pen, field);
      break;
    case PAGES:
    case CHOICE:
      ::chosen(pen, field);
      break;
    case MARKS:
      ::marked(pen, field);
      break;
    case COLOUR:
    case RAMP:
      ::coloured(pen, field);
      break;
    case CELL:
      ::celled(pen, field);
      break;
    default:
      return;
  }
  pen.y += ROW;
}
