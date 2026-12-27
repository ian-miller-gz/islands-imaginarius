// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.stroke.hpp"

namespace PHOTO::TOOLS::SMUDGE {

constexpr Whole MOST = 300;

struct Smudge;

auto begin(
  const PICTURE::Picture &picture, const STROKE::Tip &tip, Float strength,
  Flag all) -> std::shared_ptr<Smudge>;

void reach(Smudge &smudge, const STROKE::Place &place);

auto owed(const Smudge &smudge) -> Whole;

auto turn(Smudge &smudge, const WORK::Share &share, Float seconds)
  -> const PICTURE::Picture &;

}  // namespace PHOTO::TOOLS::SMUDGE
