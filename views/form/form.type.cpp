// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "form.hpp"
#include "form.page.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::state;

void whole(GUI::Handle page, const String &cell) {
  const SHEET::Sheet &sheet = state().sheet;
  const Whole at = SHEET::find(sheet, cell.substr(cell.rfind('.') + 1));
  if (at == NONE) return;
  const auto &[values, tab, acted] = state().values;
  const String text = SHEET::written(
    sheet.fields[at], values[SHEET::place(sheet, at, tab, values)]);
  GUI::set(page, cell.c_str(), GUI::Text{text});
  GUI::set(page, cell.c_str(), GUI::Caret{text.size(), 0});
}

}  // namespace

void PHOTO::VIEWS::FORM::type(GUI::Handle page) {
  const String cell = first(state().sheet);
  if (cell.empty()) return;
  GUI::edit(page, cell.c_str());
  ::whole(page, cell);
}

void PHOTO::VIEWS::FORM::opened() {
  const GUI::Handle page = FACE::GET::page(NAME);
  static_cast<void>(VALUES::turn(NAME, state().sheet, state().values));
  type(page);
}

void PHOTO::VIEWS::FORM::sift(GUI::Handle page) {
  if (!GUI::GET::seated(page)) return;
  const String cell(GUI::GET::editing(page));
  String text(GUI::GET::text(page, cell.c_str()));
  if (std::erase_if(text, [](Char sign) { return (sign | 32) == 'p'; }) == 0)
    return;
  previewed() = !previewed();
  state().owed = true;
  if (text.empty()) return ::whole(page, cell);
  GUI::set(page, cell.c_str(), GUI::Text{text});
  GUI::set(page, cell.c_str(), GUI::Caret{text.size(), text.size()});
}
