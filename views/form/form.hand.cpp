// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.form.hand.hpp"

#include <algorithm>
#include <format>

#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::state;

auto stands() -> Flag { return RAISED::GET::stands(FORM::NAME); }

auto single(SHEET::Kind kind) -> Flag {
  return kind == SHEET::NUMBER || kind == SHEET::TICK ||
         kind == SHEET::CHOICE || kind == SHEET::MARKS;
}

auto told(const SHEET::Field &field, Float value) -> String {
  const Whole word = Whole(value);
  return std::format(
    " {} {}", field.id,
    word < field.words.size() ? String(field.words[word])
                              : SHEET::written(field, value));
}

void told(const SHEET::Sheet &sheet, const SHEET::Field &field, Float value) {
  const GUI::Handle page = FACE::GET::page(FORM::NAME);
  const STRING::Hot cell = VALUES::kept(String(sheet.name) + "." + field.id);
  if (field.kind == SHEET::NUMBER)
    GUI::set(page, cell, GUI::Text{VALUES::shown(sheet, field, value)});
  GUI::edit(page, "");
}

}  // namespace

auto PHOTO::VIEWS::FORM::HAND::give(const String &field, Float value) -> Flag {
  if (!::stands()) return false;
  auto &[values, page, acted] = state().values;
  const SHEET::Sheet &sheet = state().sheet;
  const Whole at = SHEET::find(sheet, field);
  if (at == NONE || !::single(sheet.fields[at].kind)) return false;
  values[SHEET::place(sheet, at, page, values)] = value;
  values = SHEET::held(sheet, std::move(values));
  state().owed = true;
  ::told(sheet, sheet.fields[at], value);
  return true;
}

void PHOTO::VIEWS::FORM::HAND::open(Whole page) {
  if (::stands())
    state().values.page = std::min(page, SHEET::pages(state().sheet) - 1);
}

void PHOTO::VIEWS::FORM::HAND::preview(Flag on) {
  previewed() = on;
  if (::stands()) state().owed = true;
}

void PHOTO::VIEWS::FORM::HAND::reset() {
  if (::stands()) FORM::reset();
}

void PHOTO::VIEWS::FORM::HAND::apply() {
  if (::stands()) state().called = true;
}

auto PHOTO::VIEWS::FORM::HAND::said() -> String {
  if (!::stands()) return "form none";
  const auto &[values, page, acted] = state().values;
  const SHEET::Sheet &sheet = state().sheet;
  String line = std::format("form {} page {}", sheet.name, page);
  for (Whole at = 0; at < sheet.fields.size(); ++at)
    if (::single(sheet.fields[at].kind))
      line +=
        ::told(sheet.fields[at], values[SHEET::place(sheet, at, page, values)]);
  return line + (previewed() ? " preview on" : " preview off") +
         (state().opened ? " open" : " waiting");
}
