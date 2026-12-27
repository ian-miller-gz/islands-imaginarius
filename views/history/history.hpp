// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::PAST {

constexpr STRING::Hot NAME = "history", LIST = "history.rows";

void press(GUI::Handle page, Whole document);

void rows(GUI::Handle page, Whole document);

}  // namespace PHOTO::VIEWS::PAST
