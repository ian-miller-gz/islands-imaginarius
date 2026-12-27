// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../work.hpp"

namespace PHOTO::TOOLS::RANGE {

struct Samples {
  Vector<PICTURE::Colour> in;
  Vector<PICTURE::Colour> out;
  auto operator==(const Samples &) const -> Flag = default;
};

struct Rule {
  Samples samples;
  Float fuzziness = 40;
  Flag invert = false;
  auto operator==(const Rule &) const -> Flag = default;
};

auto joined(
  Samples samples, PICTURE::Colour colour, Flag taken, Float fuzziness)
  -> Samples;

auto covered(
  const PICTURE::Picture &picture, const Rule &rule, const WORK::Share &share)
  -> PICTURE::Cover;

}  // namespace PHOTO::TOOLS::RANGE
