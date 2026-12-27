// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.handles.hpp"

namespace PHOTO::TOOLS::HANDLES {

struct Pull {
  const Box &start;
  Part part;
  Spot by;
  const Chord &chord;
};

constexpr auto cornered(Part part) -> Flag {
  return part <= WEST && part % 2 == 0;
}

auto handle(const Corners &corners, Part part) -> Spot;

auto laid(const Box &box, const RESAMPLE::Matrix &matrix) -> Box;

auto bent(const Box &start, const Corners &corners) -> Box;

auto scaled(const Pull &pull) -> Box;

auto turned(const Pull &pull, Spot from) -> Box;

auto distorted(const Pull &pull) -> Box;

auto skewed(const Pull &pull) -> Box;

auto receding(const Pull &pull) -> Box;

}  // namespace PHOTO::TOOLS::HANDLES
