// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "values.written.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Row;

constexpr Float RIM = 1.0f, THUMB = 4.0f;

void filled(const Row &row, const String &bar, Float at) {
  const SHEET::Field &field = VALUES::field(row);
  const auto [x, y] = GUI::GET::position(row.document, bar.c_str());
  const Float wide = GUI::GET::extent(row.document, bar.c_str()).w;
  if (*field.ground != '\0')
    return void(GUI::set(
      row.document, (bar + ".thumb").c_str(),
      GUI::Position{x + std::round(at * (wide - ::THUMB)), y}));
  if (!SHEET::spans(field)) return;
  const Float zero = SHEET::along(field, 0.0f), west = std::min(at, zero);
  const String fill = bar + ".fill";
  const Float deep = GUI::GET::extent(row.document, fill.c_str()).h;
  GUI::set(
    row.document, fill.c_str(), GUI::Position{x + west * wide, y + ::RIM});
  GUI::set(
    row.document, fill.c_str(),
    GUI::Extent{std::abs(at - zero) * wide, deep});
}

}  // namespace

void PHOTO::VIEWS::VALUES::wrote(
  const Row &row, const String &bar, Flag opens) {
  const SHEET::Field &field = VALUES::field(row);
  const Float now = value(row);
  const Flag rests = GUI::GET::value(row.document, row.id) > FAR;
  if (rests) GUI::edit(row.document, "");
  GUI::set(row.document, row.id, GUI::Dial{.resting = RESTS});
  GUI::set(row.document, row.id, GUI::Value{0.0f});
  if (!bar.empty()) {
    GUI::set(row.document, bar.c_str(), GUI::Value{SHEET::along(field, now)});
    ::filled(row, bar, SHEET::along(field, now));
  }
  const Flag open = !rests && GUI::GET::seated(row.document) &&
                    GUI::GET::editing(row.document) == row.id;
  if (!open)
    GUI::set(row.document, row.id, GUI::Text{shown(row.sheet, field, now)});
  if (opens || rests) GUI::edit(row.document, row.id, true);
  if (!rests) return;
  const Whole size = String(GUI::GET::text(row.document, row.id)).size();
  GUI::set(row.document, row.id, GUI::Caret{size, 0});
}
