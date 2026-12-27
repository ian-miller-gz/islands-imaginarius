// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "split/split.hpp"
#include "views.surface.internal.hpp"
#include "views.surface.sight.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Look;

auto alone(Whole region, const Look &look, Whole level) -> Whole {
  for (Whole other = 0; other < std::min(region, SPLIT::REGIONS); ++other)
    if (const auto *trial = SURFACE::apart(look.document, other))
      if (trial->level == level) return region;
  return NONE;
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::tried(
  Whole region, const Look &look, const PICTURE::Picture &trial)
  -> const Screen * {
  Screen &one = SURFACE::screen(
    look.document, trial.level, ::alone(region, look, trial.level), trial.size);
  compare(one, seen(look.document, trial));
  const Vector<Whole> view = viewed(look, trial.size, trial.level);
  finish(one, late(one, view), 0.0f);
  note(region, look.document, 0);
  return &one;
}
