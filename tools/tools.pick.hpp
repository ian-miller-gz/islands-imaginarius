// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../picture.hpp"

namespace PHOTO::TOOLS::PICK {

auto picks(Flag held, Flag alt, Flag draws) -> Flag;

auto sampled(
  const PICTURE::SEARCH::Reader &read, PICTURE::Size size, PICTURE::Cell at,
  Whole side) -> std::optional<PICTURE::Colour>;

}  // namespace PHOTO::TOOLS::PICK
