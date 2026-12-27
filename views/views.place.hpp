// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::PLACE {

void ask();

void lay(Whole document, const Vector<String> &paths);

namespace GET {

auto able() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::PLACE
