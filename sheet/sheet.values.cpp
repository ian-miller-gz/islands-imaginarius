// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sheet.values.internal.hpp"

namespace {
using namespace PHOTO;

void add(SHEET::Values &made, const SHEET::Values &more) {
  made.insert(made.end(), more.begin(), more.end());
}

}  // namespace

auto PHOTO::SHEET::pages(const Sheet &sheet) -> Whole {
  for (const Field &field : sheet.fields)
    if (field.kind == PAGES) return std::max<Whole>(field.words.size(), 1);
  return 1;
}

auto PHOTO::SHEET::opening(const Sheet &sheet) -> Whole {
  for (const Field &field : sheet.fields)
    if (field.kind == PAGES)
      return std::min(Whole(field.resting), pages(sheet) - 1);
  return 0;
}

auto PHOTO::SHEET::times(const Sheet &sheet, const Field &field) -> Whole {
  return field.paged ? pages(sheet) : 1;
}

auto PHOTO::SHEET::rest(const Sheet &sheet) -> Values {
  Values made;
  for (const Field &field : sheet.fields)
    for (Whole page = 0; page < times(sheet, field); ++page)
      ::add(made, rested(field, page));
  return made;
}

auto PHOTO::SHEET::place(
  const Sheet &sheet, Whole field, Whole page, const Values &values) -> Whole {
  Whole at = 0;
  for (Whole one = 0; one < sheet.fields.size() && one <= field; ++one) {
    const Field &held = sheet.fields[one];
    const Whole all = times(sheet, held);
    const Whole passed = one < field ? all : std::min(page, all - 1);
    for (Whole turn = 0; turn < passed; ++turn) at += length(held, values, at);
  }
  return at;
}

auto PHOTO::SHEET::held(const Sheet &sheet, Values values) -> Values {
  Values made;
  Whole at = 0;
  for (const Field &field : sheet.fields)
    for (Whole page = 0; page < times(sheet, field); ++page) {
      const Values rests = rested(field, page);
      if (rests.empty()) continue;
      const Values one = taken(field, values, at);
      const Whole passed = length(field, values, at);
      ::add(made, one.empty() ? rests : one);
      at = passed == 0 ? values.size() : std::min(at + passed, values.size());
    }
  for (; at < values.size(); ++at)
    made.push_back(std::isfinite(values[at]) ? values[at] : 0);
  return made;
}

auto PHOTO::SHEET::find(const Sheet &sheet, std::string_view id) -> Whole {
  const auto found = std::ranges::find_if(
    sheet.fields, [&](const Field &field) { return field.id == id; });
  return found == sheet.fields.end() ? PHOTO::NONE
                                     : Whole(found - sheet.fields.begin());
}

auto PHOTO::SHEET::number(const Sheet &sheet, Role role) -> Whole {
  if (role == Role::NONE) return PHOTO::NONE;
  const auto found = std::ranges::find(sheet.fields, role, &Field::role);
  return found == sheet.fields.end() ? PHOTO::NONE
                                     : Whole(found - sheet.fields.begin());
}

auto PHOTO::SHEET::told(
  const Sheet &sheet, const Values &values, std::string_view id, Whole page)
  -> Float {
  const Whole field = find(sheet, id);
  if (field == PHOTO::NONE) return 0;
  const Whole at = place(sheet, field, page, values);
  return at < values.size() ? values[at] : 0;
}
