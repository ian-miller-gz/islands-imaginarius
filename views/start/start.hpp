// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"
#include "start.plan.hpp"

namespace PHOTO::VIEWS::START {

constexpr STRING::Hot PAGE = "start";

auto files() -> Vector<SESSION::RECENT::Fact>;

void seat(GUI::Handle page, const String &id, const ROOM::Box &box);

void write(
  GUI::Handle page, const String &row, const SESSION::RECENT::Fact &fact,
  Float wide, Flag broad);

void lay(GUI::Handle page, const Plan &plan);

void press(GUI::Handle page);

}  // namespace PHOTO::VIEWS::START
