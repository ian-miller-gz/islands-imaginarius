// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "tools.carry.hpp"

namespace PHOTO::TOOLS::CARRY {

constexpr Float INDENT = 12.0f;

struct Landing {
  Whole gap = 0;
  Whole group = 0;
  Whole line = NONE;
  Whole depth = 0;
  auto operator==(const Landing &) const -> Flag = default;
};

auto landed(
  const PICTURE::Picture &picture, const Vector<PICTURE::TREE::Line> &lines,
  Point at) -> Landing;

auto dropped(
  const PICTURE::Picture &picture, const Vector<Whole> &layers,
  const Landing &landing, Flag copy) -> PICTURE::Edit;

}  // namespace PHOTO::TOOLS::CARRY
