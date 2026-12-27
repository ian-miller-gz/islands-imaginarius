// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"
#include "../views.quick.hpp"

namespace PHOTO::VIEWS::QUICK {

void settle(Whole document);

auto blank(const PICTURE::Picture &picture) -> Flag;

void hands();

}  // namespace PHOTO::VIEWS::QUICK
