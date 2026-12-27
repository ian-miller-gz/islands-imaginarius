// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.form.hpp"

namespace PHOTO::VIEWS::FORM::HAND {

auto give(const String &field, Float value) -> Flag;

void open(Whole page);

void preview(Flag on);

void reset();

void apply();

auto said() -> String;

}  // namespace PHOTO::VIEWS::FORM::HAND
