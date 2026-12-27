// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "raised.menu.internal.hpp"

auto PHOTO::VIEWS::MENU::lead(Whole row) -> Flag {
  const Standing &first = state(FIRST);
  if (row >= first.lines.size()) return false;
  const Line &line = first.lines[row];
  if (!line.able || *line.leads == '\0') return false;
  if (std::string_view(state(SECOND).name) == line.leads) return true;
  Vector<Line> rows = lines(line.leads);
  if (rows.empty()) return false;
  clear(SECOND);
  fill(SECOND, line.leads, std::move(rows), true);
  state(SECOND).row = row;
  mark(FIRST, row);
  settle(SECOND);
  return true;
}

void PHOTO::VIEWS::MENU::beside(STRING::Hot menu) {
  const Vector<Line> &rows = state(FIRST).lines;
  const auto at = std::ranges::find_if(
    rows, [&](const Line &one) { return std::string_view(one.leads) == menu; });
  static_cast<void>(lead(Whole(at - rows.begin())));
}
