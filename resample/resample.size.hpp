// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "resample.read.hpp"

namespace PHOTO::RESAMPLE {

auto sized(
  Planes from, PICTURE::Size to, Reading reading, const WORK::Share &share)
  -> PICTURE::Tiles;

auto sized(
  Covers from, PICTURE::Size to, Reading reading, const WORK::Share &share)
  -> PICTURE::Cover;

}  // namespace PHOTO::RESAMPLE
