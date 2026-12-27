// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.roster.hpp"

namespace PHOTO::VIEWS::ROSTER {

struct Stroke {
  Flag on = false, repeated = false;
};

auto met(const KEYS::Chord &struck, const Stroke &how) -> Flag;

}  // namespace PHOTO::VIEWS::ROSTER
