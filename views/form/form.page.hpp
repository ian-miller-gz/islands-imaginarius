// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../sheet.hpp"

namespace PHOTO::VIEWS::FORM {

constexpr STRING::Hot PANEL = "form.window";

auto page(const SHEET::Sheet &sheet, const SHEET::Text &text) -> String;

auto first(const SHEET::Sheet &sheet) -> String;

}  // namespace PHOTO::VIEWS::FORM
