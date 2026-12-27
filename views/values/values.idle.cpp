// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::VALUES::idle(const Row &row) -> Flag {
  const STRING::Hot tick = field(row).unless;
  return *tick && SHEET::told(row.sheet, row.standing.values, tick) > 0;
}

void PHOTO::VIEWS::VALUES::dimmed(const Row &row) {
  if (*field(row).unless == '\0') return;
  CELLS::dim(row.document, row.id, idle(row));
  const STRING::Hot style = idle(row) ? "paper.idle" : "paper";
  GUI::set(
    row.document, (String(row.id) + ".value").c_str(),
    GUI::GET::style(row.document, style).edge);
}
