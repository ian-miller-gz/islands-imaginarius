// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.menu.hpp"

namespace PHOTO::VIEWS::MENU {

void act(const Row &row);

void watch(void (*told)(STRING::Hot id));

}  // namespace PHOTO::VIEWS::MENU
