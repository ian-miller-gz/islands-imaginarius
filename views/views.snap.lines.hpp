// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../ruler.hpp"
#include "views.snap.hpp"

namespace PHOTO::VIEWS::SNAP {

struct Asked {
  Whole region = 0;
  Vector<Whole> besides;
  Flag guides = true;
};

auto reach(Whole region) -> Float;

auto pace(Whole region) -> Float;

auto lines(const Asked &asked) -> PHOTO::RULER::SNAP::Lines;

void mark(
  Whole region, const PHOTO::RULER::SNAP::Caught &across,
  const PHOTO::RULER::SNAP::Caught &down);

}  // namespace PHOTO::VIEWS::SNAP
