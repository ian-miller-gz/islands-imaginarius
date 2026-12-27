// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::SESSION::REVERT {

void ask(Whole document);

void turn();

namespace GET {

auto able(Whole document) -> Flag;

}  // namespace GET

}  // namespace PHOTO::SESSION::REVERT
