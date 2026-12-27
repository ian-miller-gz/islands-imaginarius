// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../viewport.hpp"
#include "tools.clone.hpp"
#include "tools.stroke.hpp"

namespace PHOTO::TOOLS::CLONE {

auto stamped(const STROKE::Tip &tip, Whole side) -> Vector<PICTURE::Channel>;

struct Look {
  VIEWPORT::Point at;
  Float wide = 0;
  Whole side = 0;
};

auto needed(const From &from, const Look &look) -> Vector<Whole>;

auto looked(
  const From &from, const Look &look, const Vector<PICTURE::Channel> &tip)
  -> Vector<Byte>;

}  // namespace PHOTO::TOOLS::CLONE
