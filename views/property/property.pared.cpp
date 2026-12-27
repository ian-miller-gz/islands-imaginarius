// SPDX-License-Identifier: AGPL-3.0-or-later
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

using Asked = auto (*)(
  GUI::Handle page, const RECIPE::Row &row, VALUES::Standing &standing)
  -> VALUES::Told;
Asked asked = nullptr;

auto answered(const RECIPE::Row &row, Whole field) -> Flag {
  switch (row.sheet.fields[field].kind) {
    case SHEET::BOARD:
      return VALUES::GET::board(row.sheet, field) != nullptr;
    case SHEET::ACT:
      return ::asked != nullptr && row.seed != nullptr;
    default:
      return true;
  }
}

auto pared(const RECIPE::Row &row) -> SHEET::Sheet {
  SHEET::Sheet made{.name = row.sheet.name, .title = row.sheet.title};
  for (Whole field = 0; field < row.sheet.fields.size(); ++field)
    if (::answered(row, field)) made.fields.push_back(row.sheet.fields[field]);
  return made;
}

}  // namespace

void PHOTO::VIEWS::PROPERTY::seeds(Asked asked) { ::asked = asked; }

auto PHOTO::VIEWS::PROPERTY::pared(const RECIPE::Row &row)
  -> const SHEET::Sheet * {
  static Map<String, SHEET::Sheet> kept;
  const auto at = kept.find(row.sheet.name);
  return at != kept.end()
           ? &at->second
           : &kept.emplace(row.sheet.name, ::pared(row)).first->second;
}

auto PHOTO::VIEWS::PROPERTY::seeded(
  GUI::Handle page, VALUES::Standing &standing) -> VALUES::Told {
  const SESSION::DOCUMENTS::Document &front =
    SESSION::DOCUMENTS::GET::document(SESSION::DOCUMENTS::GET::front());
  const PICTURE::Rule &rule =
    PICTURE::layer(front.picture, front.picture.aimed).rule;
  const RECIPE::Row *row = rule ? RECIPE::row(rule->name) : nullptr;
  if (::asked == nullptr || row == nullptr || row->seed == nullptr)
    return VALUES::STILL;
  const SHEET::Sheet *sheet = stands().sheet;
  if (sheet == nullptr || String(sheet->name) != row->sheet.name)
    return VALUES::STILL;
  return ::asked(page, *row, standing);
}
