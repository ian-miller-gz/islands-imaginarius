// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.hpp"

#include <algorithm>
#include <set>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Row;
using VALUES::Told;

Map<String, Flag> pulling;

auto polled(const Row &row) -> Told {
  switch (VALUES::field(row).kind) {
    case SHEET::NUMBER:
      return VALUES::numbered(row);
    case SHEET::TICK:
      return VALUES::ticked(row);
    case SHEET::CHOICE:
    case SHEET::MARKS:
      return VALUES::chosen(row);
    case SHEET::PAGES:
      return VALUES::paged(row);
    case SHEET::COLOUR:
      return VALUES::coloured(row);
    case SHEET::RAMP:
      return VALUES::ramped(row);
    case SHEET::ACT:
      return VALUES::acted(row);
    default:
      return VALUES::boarded(row);
  }
}

auto settled(STRING::Hot page, Told told) -> Told {
  Flag &pulled = ::pulling[page];
  const Flag held =
    GUI::GET::held(FACE::GET::page(page)) || VALUES::mixing(page) ||
    VALUES::ramping(page);
  const Flag ends = pulled && !held && told != VALUES::PULLED;
  pulled = told == VALUES::PULLED || (pulled && !ends);
  if (told == VALUES::SET) pulled = false;
  return ends ? VALUES::SET : told;
}

}  // namespace

auto PHOTO::VIEWS::VALUES::kept(const String &id) -> STRING::Hot {
  static std::set<String> ids;
  return ids.insert(id).first->c_str();
}

auto PHOTO::VIEWS::VALUES::field(const Row &row) -> const SHEET::Field & {
  return row.sheet.fields[row.field];
}

auto PHOTO::VIEWS::VALUES::resting(const Row &row) -> Float {
  const SHEET::Field &field = VALUES::field(row);
  const Vector<Float> &rests = field.rests;
  const Flag own = row.standing.page < rests.size() && field.paged;
  return own ? rests[row.standing.page] : field.resting;
}

auto PHOTO::VIEWS::VALUES::value(const Row &row) -> Float & {
  auto &[values, page, acted] = row.standing;
  return values[SHEET::place(row.sheet, row.field, page, values)];
}

auto PHOTO::VIEWS::VALUES::pressed(const Row &row, const String &id) -> Flag {
  return FACE::GET::over() == row.document &&
         GUI::GET::clicked(row.document, id.c_str());
}

auto PHOTO::VIEWS::VALUES::turn(
  STRING::Hot page, const SHEET::Sheet &sheet, Standing &standing) -> Told {
  const GUI::Handle document = FACE::GET::page(page);
  if (document == GUI::NONE) return STILL;
  standing.values = SHEET::held(sheet, std::move(standing.values));
  standing.page = std::min(standing.page, SHEET::pages(sheet) - 1);
  standing.acted = NONE;
  Told told = STILL;
  const auto poll = [&](Flag paged) {
    for (Whole one = 0; one < sheet.fields.size(); ++one) {
      if ((sheet.fields[one].kind == SHEET::PAGES) != paged) continue;
      const STRING::Hot id =
        kept(String(sheet.name) + "." + sheet.fields[one].id);
      told =
        std::max(told, ::polled({page, document, sheet, one, id, standing}));
    }
  };
  poll(false);
  poll(true);
  return ::settled(page, told);
}
