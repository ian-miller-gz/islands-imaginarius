// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>
#include <optional>

#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::FILL::EDGE {

using TOOLS::EDGING::Look;

struct Trial {
  Whole document = 0;
  Whole number = 0;
  Look asked;
  std::optional<Look> made;
  std::shared_ptr<const PICTURE::Cover> shape;
  Flag stands = false;
  Flag shows = false, works = false, lands = false;
};
auto trial() -> Trial &;

auto look(const SHEET::Values &values) -> Look;

void begin();

auto open() -> Flag;

void show(const SHEET::Values &values);
void rest();

void land(const SHEET::Values &values);

auto drop() -> Flag;

}  // namespace PHOTO::VIEWS::FILL::EDGE
