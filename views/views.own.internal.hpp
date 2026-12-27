// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.own.hpp"

namespace PHOTO::VIEWS::OWN {

struct Kept {
  const SHEET::Sheet *sheet = nullptr;
  SHEET::Values values;
  Shape shape;
};

auto kept() -> Vector<Kept> &;

auto found(std::string_view tool) -> Kept *;

}  // namespace PHOTO::VIEWS::OWN
