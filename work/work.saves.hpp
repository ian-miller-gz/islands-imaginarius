// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "work.hpp"

namespace PHOTO::WORK::SAVES {

void ask(Job job);

void turn();

auto share(Whole parts, const Part &part) -> Flag;

void finish();

void leave();

namespace GET {

auto waiting() -> Whole;

}  // namespace GET

}  // namespace PHOTO::WORK::SAVES
