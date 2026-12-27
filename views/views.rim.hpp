// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::RIM {

void set(Float deep);

namespace GET {

auto deep() -> Float;

}  // namespace GET

}  // namespace PHOTO::VIEWS::RIM
