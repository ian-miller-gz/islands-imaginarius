// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../palette.hpp"
#include "../../sheet.hpp"

namespace PHOTO::VIEWS::FORM {

constexpr Whole CHANCES = 65536;

struct Given {
  PHOTO::PALETTE::Colour ink, ground;
  Whole chance = 1;
};

auto shown(const SHEET::Sheet &sheet) -> SHEET::Sheet;

auto filled(const SHEET::Sheet &sheet, SHEET::Values values, const Given &given)
  -> SHEET::Values;

auto renewed(const SHEET::Sheet &sheet, SHEET::Values values, Whole chance)
  -> SHEET::Values;

}  // namespace PHOTO::VIEWS::FORM
