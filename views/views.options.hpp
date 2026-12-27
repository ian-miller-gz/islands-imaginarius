// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../sheet.hpp"
#include "raised/raised.hpp"

namespace PHOTO::VIEWS::OPTIONS {

constexpr STRING::Hot NAME = "options";
constexpr STRING::Hot TIP = "options.tip";

auto turn(SHEET::Role role, Integer turns) -> Flag;

auto give(SHEET::Role role, Float value) -> Flag;

void spare(auto (*take)(SHEET::Role role, Float value) -> Flag);

void tipped(void (*raise)(const RAISED::Control &at));

namespace GET {

auto barred() -> Flag;

auto told(std::string_view id) -> Float;

}  // namespace GET

}  // namespace PHOTO::VIEWS::OPTIONS
