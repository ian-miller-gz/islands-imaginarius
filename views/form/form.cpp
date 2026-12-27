// SPDX-License-Identifier: AGPL-3.0-or-later
#include "form.hpp"

#include <string_view>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../views.hpp"
#include "form.last.hpp"
#include "form.page.hpp"
#include "form.seeded.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::Form;
using FORM::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto refused(const Form &form) -> Flag {
  if (form.use == FORM::EDIT) return form.open != nullptr && !form.open();
  return !DOCUMENTS::free(DOCUMENTS::GET::front());
}

void struck(const Form &form) {
  if (form.use == FORM::EDIT) {
    if (form.land != nullptr) form.land(SHEET::rest(form.sheet));
    return;
  }
  const RECIPE::Row *row = RECIPE::row(form.sheet.name);
  if (row != nullptr && row->seed != nullptr) return FORM::seeded(*row);
  static_cast<void>(FORM::apply(
    RECIPE::made(form.sheet.name, FORM::filled(form.sheet)), form.sheet.title));
}

void begin(const Form &form, SHEET::Sheet sheet) {
  state() = {
    .form = form,
    .sheet = std::move(sheet),
    .values =
      {.values = FORM::begun(form, false), .page = SHEET::opening(form.sheet)},
    .given = FORM::given(),
    .document = DOCUMENTS::GET::front(),
    .tries = form.use != FORM::EDIT || form.tried != nullptr,
    .owed = true};
  FORM::previewed() = true;
  const String page = FORM::page(state().sheet, VIEWS::TEXT::said);
  FACE::give(FORM::NAME, {page.begin(), page.end()});
}

}  // namespace

auto PHOTO::VIEWS::FORM::state() -> Standing & {
  static Standing now;
  return now;
}

auto PHOTO::VIEWS::FORM::previewed() -> Flag & {
  static Flag on = true;
  return on;
}

auto PHOTO::VIEWS::FORM::kept() -> Map<String, SHEET::Values> & {
  static Map<String, SHEET::Values> values;
  return values;
}

void PHOTO::VIEWS::FORM::raise(const String &name, const RAISED::Control &at) {
  const Form *form = found(name);
  if (form == nullptr || DOCUMENTS::GET::front() == 0) return;
  const Flag again = name == GET::standing();
  RAISED::lower(NAME);
  if (again || RAISED::GET::stands(NAME) || ::refused(*form)) return;
  SHEET::Sheet sheet = heard(form->sheet);
  if (sheet.fields.empty()) return ::struck(*form);
  ::begin(*form, std::move(sheet));
  RAISED::raise(NAME, at);
  RAISED::title(form->sheet.title);
}

void PHOTO::VIEWS::FORM::raise(const String &name) {
  if (const Form *form = found(name)) raise(name, BAR::at(form->menu));
}

auto PHOTO::VIEWS::FORM::GET::picks() -> Flag {
  return RAISED::GET::stands(NAME) && state().form.picks;
}

auto PHOTO::VIEWS::FORM::GET::standing() -> STRING::Hot {
  return RAISED::GET::stands(NAME) ? state().form.sheet.name : "";
}
