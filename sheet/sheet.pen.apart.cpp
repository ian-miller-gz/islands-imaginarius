// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "sheet.pen.hpp"

void PHOTO::SHEET::spaced(Pen &pen, const Field &field) {
  const std::string_view own = field.id;
  if (pen.x > 0) pen.x += own == "apply" ? APART : AIR;
  if (own == "cancel")
    pen.x = std::max(pen.x, pen.frame.wide - 2 * BUTTON - APART);
}
