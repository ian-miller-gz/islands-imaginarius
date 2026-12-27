// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../viewport.hpp"

namespace PHOTO::VIEWS::DROPPED {

void place(
  void (*take)(const Vector<String> &paths, Whole region, VIEWPORT::Point at));

}  // namespace PHOTO::VIEWS::DROPPED
