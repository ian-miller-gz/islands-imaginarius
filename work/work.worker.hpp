// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "work.hpp"

namespace PHOTO::WORK {

void hand(Desk &desk);

auto taken(Desk &desk) -> Flag;

void wait(Desk &desk);

void together(Desk &desk, Whole hands, const std::function<void()> &each);

void join(Desk &desk);
void rest(Desk &desk);

}  // namespace PHOTO::WORK
