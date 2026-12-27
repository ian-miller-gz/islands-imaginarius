// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::START {

void sample();

namespace GET {

auto stands() -> Flag;

auto rows() -> Vector<String>;

auto making() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::START
