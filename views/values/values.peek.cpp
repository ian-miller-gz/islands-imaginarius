// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "values.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::VALUES::GET::escaped(STRING::Hot page) -> Flag {
  return typing().id.empty() && !GUI::GET::seated(FACE::GET::page(page));
}

auto PHOTO::VIEWS::VALUES::shown(
  const SHEET::Sheet &sheet, const SHEET::Field &field, Float value)
  -> String {
  const String zero = String("field.") + field.id + ".zero";
  if (value == 0 && PHOTO::TEXT::stated(zero)) return PHOTO::TEXT::get(zero);
  return SHEET::written(field, value) +
         SHEET::unit(sheet, field, VIEWS::TEXT::said);
}

auto PHOTO::VIEWS::VALUES::peek(
  STRING::Hot page, const SHEET::Sheet &sheet, Standing &standing) -> Flag {
  const GUI::Handle document = FACE::GET::page(page);
  if (!GUI::GET::seated(document)) return false;
  const String open = String(GUI::GET::editing(document));
  for (Whole one = 0; one < sheet.fields.size(); ++one) {
    const SHEET::Field &field = sheet.fields[one];
    const STRING::Hot id = kept(String(sheet.name) + "." + field.id);
    if (field.kind != SHEET::NUMBER || open != id) continue;
    const String text = String(GUI::GET::text(document, id));
    Float &now = value({page, document, sheet, one, id, standing});
    const Float typed = SHEET::read(field, text).value_or(now);
    if (typed == now || shown(sheet, field, now) == text) return false;
    now = typed;
    return true;
  }
  return false;
}
