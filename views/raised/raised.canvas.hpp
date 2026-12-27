// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.room.hpp"

namespace PHOTO::VIEWS::RAISED {

auto offer(auto (*canvas)() -> ROOM::Box) -> Flag;

void carry(const ROOM::Box &box);

auto spread(Float wide, Float deep) -> ROOM::Box;

}  // namespace PHOTO::VIEWS::RAISED
