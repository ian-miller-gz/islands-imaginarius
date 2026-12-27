// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sheet.steps.hpp"

namespace {
using namespace PHOTO;

struct Stride {
  Float until = 0, by = 1;
};

constexpr Stride STRIDES[] = {
  {10, 1}, {50, 5}, {100, 10}, {200, 25}, {300, 50}};
constexpr Float LONGEST = 100, WAITS = 0.5f, TEN = 10, WHOLE = 100;

auto stride(Float size, Flag up) -> Float {
  for (const auto &[until, by] : ::STRIDES)
    if (size < until || (!up && size == until)) return by;
  return ::LONGEST;
}

}  // namespace

auto PHOTO::SHEET::sized(Float size, Integer turns) -> Float {
  for (; turns > 0; --turns) {
    const Float by = ::stride(size, true);
    size = (std::floor(size / by) + 1) * by;
  }
  for (; turns < 0; ++turns) {
    const Float by = ::stride(size, false);
    size = std::max((std::ceil(size / by) - 1) * by, 1.0f);
  }
  return size;
}

auto PHOTO::SHEET::typed(Digits &digits, Whole digit, Float now) -> Float {
  const Float waited = now - digits.when;
  if (digits.when >= 0 && waited >= 0 && waited <= ::WAITS) {
    digits.when = -1;
    return Float(digits.first) * ::TEN + Float(digit);
  }
  digits = {now, digit};
  return digit == 0 ? ::WHOLE : Float(digit) * ::TEN;
}
