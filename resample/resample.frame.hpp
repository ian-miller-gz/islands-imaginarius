// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../composite.hpp"
#include "../work.hpp"
#include "resample.size.hpp"

namespace PHOTO::RESAMPLE::FRAMES {

struct Want {
  PICTURE::Size size;
  Matrix lie;
  Reading reading = PICTURE::BICUBIC;
  Float dots = 0;
};

auto scaled(PICTURE::Size from, PICTURE::Size to) -> Matrix;

auto turned(PICTURE::Size from, double degrees) -> Want;

auto flipped(PICTURE::Size from, Flag down) -> Want;

auto parts(const PICTURE::Picture &picture, const Want &want) -> Whole;

auto framed(
  const PICTURE::Picture &picture, const COMPOSITE::Levels &levels,
  const Want &want, const String &act, const WORK::Share &share)
  -> PICTURE::Edit;

}  // namespace PHOTO::RESAMPLE::FRAMES
