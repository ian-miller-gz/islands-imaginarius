// SPDX-License-Identifier: AGPL-3.0-or-later
#include "form.last.hpp"

#include <random>
#include <string_view>
#include <utility>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace COLOURS = SESSION::COLOURS;

constexpr std::string_view FILTERS = "filter.";
FORM::Last last;

auto drawn() -> Whole {
  std::random_device device;
  return Whole(device()) % FORM::CHANCES;
}

auto toned(PHOTO::PALETTE::Colour colour) -> RECIPE::TONE::Three {
  constexpr Float WHOLE = PHOTO::PALETTE::WHOLE;
  return {colour.red / WHOLE, colour.green / WHOLE, colour.blue / WHOLE};
}

}  // namespace

auto PHOTO::VIEWS::FORM::filled(const SHEET::Sheet &sheet, SHEET::Values values)
  -> SHEET::Values {
  return filled(sheet, std::move(values), given());
}

auto PHOTO::VIEWS::FORM::given() -> Given {
  return {COLOURS::GET::first(), COLOURS::GET::second(), ::drawn()};
}

auto PHOTO::VIEWS::FORM::begun(const Form &form, Flag fresh) -> SHEET::Values {
  if (form.begins != nullptr) return form.begins(form.sheet, fresh);
  const auto last = kept().find(form.sheet.name);
  return fresh || last == kept().end() ? resting(form.sheet) : last->second;
}

auto PHOTO::VIEWS::FORM::resting(const SHEET::Sheet &sheet) -> SHEET::Values {
  const SHEET::Sheet seen = shown(sheet);
  SHEET::Values values = SHEET::rest(seen);
  for (Whole at = 0; at < seen.fields.size(); ++at)
    if (seen.fields[at].kind == SHEET::RAMP)
      RECIPE::STOPS::put(
        values, SHEET::place(seen, at, 0, values),
        {.stops =
           {{0, ::toned(COLOURS::GET::first())},
            {100, ::toned(COLOURS::GET::second())}},
         .veils = {{0, 100}, {100, 100}}});
  return values;
}

void PHOTO::VIEWS::FORM::keep(const PICTURE::Recipe &recipe) {
  const RECIPE::Row *row = RECIPE::row(recipe.name);
  if (row != nullptr && std::string_view(row->menu).starts_with(::FILTERS))
    ::last = {recipe.name, recipe.values};
}

void PHOTO::VIEWS::FORM::repeat() {
  const RECIPE::Row *row = RECIPE::row(::last.name);
  if (row == nullptr) return;
  const SHEET::Values values = renewed(row->sheet, ::last.values, ::drawn());
  static_cast<void>(
    FORM::apply(RECIPE::made(::last.name, values), row->sheet.title));
}

auto PHOTO::VIEWS::FORM::GET::last() -> const Last & { return ::last; }

void PHOTO::VIEWS::FORM::reset() {
  Standing &now = state();
  now.values.values = begun(now.form, true);
  now.owed = true;
}
