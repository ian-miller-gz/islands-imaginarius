// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.adjust.hpp"

auto PHOTO::VIEWS::ADJUST::listed() -> Vector<const RECIPE::Row *> {
  Vector<const RECIPE::Row *> made;
  for (const RECIPE::Row &row : RECIPE::rows())
    if (row.use == RECIPE::ADJUST && row.layered) made.push_back(&row);
  std::ranges::stable_sort(
    made, {}, [](const RECIPE::Row *row) { return row->rank; });
  return made;
}
