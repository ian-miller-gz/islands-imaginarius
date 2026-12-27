// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.room.hpp"

namespace PHOTO::VIEWS::START {

constexpr Whole ROWS = 8;
constexpr Float DEEP = 26.0f;

struct Plan {
  ROOM::Box sheet;
  Flag broad = true;
  Whole rows = 0;
  Float line = 0;
  Float first = 0;
  Float drop = 0;
};
auto plan(const ROOM::Box &room, Whole files) -> Plan;

}  // namespace PHOTO::VIEWS::START
