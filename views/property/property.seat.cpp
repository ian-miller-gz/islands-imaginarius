// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "property.pull.hpp"

void PHOTO::VIEWS::PROPERTY::seat() {
  const auto &[held, sheet, wide, deep, told, turn, text] = stands();
  if (held == nullptr || sheet == nullptr || held->got == nullptr) return;
  SHEET::Values values = held->got(seen());
  standing().values = SHEET::held(*sheet, std::move(values));
  standing().page = SHEET::opening(*sheet);
}
