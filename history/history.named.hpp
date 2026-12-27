// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "history.hpp"

namespace PHOTO::HISTORY {

struct Step {
  String act;
  PICTURE::Kind kind = PICTURE::LAID;
  Flag stands = true;
  Flag now = false;
};

auto steps(const History &history) -> Whole;

auto step(const History &history, Whole place) -> Step;

auto named(PICTURE::Kind kind) -> STRING::Hot;

auto named(const PICTURE::Edit &edit) -> String;

}  // namespace PHOTO::HISTORY
