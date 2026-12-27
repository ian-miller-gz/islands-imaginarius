// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.form.hpp"
#include "form.tail.hpp"

namespace PHOTO::VIEWS::FORM {

auto given() -> Given;

auto resting(const SHEET::Sheet &sheet) -> SHEET::Values;

void keep(const PICTURE::Recipe &recipe);

}  // namespace PHOTO::VIEWS::FORM
