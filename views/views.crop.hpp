// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PHOTO::VIEWS::CROP {

using TOOLS::CROP::Crop;

constexpr STRING::Hot NAME = "crop";

void change(const Crop &crop);

auto apply() -> Flag;

auto cancel() -> Flag;

namespace GET {

auto document() -> Whole;

auto crop() -> const Crop &;

auto lie(Whole document) -> TOOLS::CROP::Lie;

auto cuts() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::CROP
