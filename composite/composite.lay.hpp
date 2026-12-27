// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.blend.hpp"

namespace PHOTO::COMPOSITE {

using Amount = std::array<Float, BATCH>;

auto amount(const PICTURE::Channel *mask, Float density, Float weight)
  -> Amount;

auto none(const Amount &amount) -> Flag;

void grain(Amount &amount, PICTURE::Cell from);

void straighten(PICTURE::Strip &strip);

void plain(
  PICTURE::Strip &under, const PICTURE::Strip &top, const Amount &above,
  Flag atop);

void lay(
  PICTURE::Strip &under, const PICTURE::Strip &top, const Amount &by,
  const Mode &mode, Flag atop = false);

void adjust(
  PICTURE::Strip &under, const PICTURE::Point &point, const Amount &by,
  const Mode &mode);

void blend(
  PICTURE::Strip &under, const PICTURE::Strip &upper, const Amount &by);

}  // namespace PHOTO::COMPOSITE
