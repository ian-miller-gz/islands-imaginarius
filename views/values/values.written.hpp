// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "values.hpp"

namespace PHOTO::VIEWS::VALUES {

constexpr Float RESTS = 1e6f, FAR = 1e5f;

void wrote(const Row &row, const String &bar, Flag opens);

}  // namespace PHOTO::VIEWS::VALUES
