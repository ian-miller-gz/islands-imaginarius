// SPDX-License-Identifier: AGPL-3.0-or-later
#include "ruler.hpp"

#include <cmath>

#include "../picture.hpp"

namespace {
using namespace PHOTO;
using RULER::Tick;

constexpr Whole TEN = 10, FURTHEST = 10'000'000;
constexpr Whole FACTORS[] = {1, 2, 5};

auto deep(Integer number, Integer pace) -> Whole {
  if (number % pace == 0) return 2;
  return pace % 2 == 0 && number % (pace / 2) == 0 ? 1 : 0;
}

}  // namespace

auto PHOTO::RULER::pace(Float scale, Float least) -> Whole {
  for (Whole power = 1; power < ::FURTHEST; power *= ::TEN)
    for (const Whole factor : ::FACTORS)
      if (Float(factor * power) * scale >= least) return factor * power;
  return ::FURTHEST;
}

auto PHOTO::RULER::step(Whole pace) -> Whole {
  return pace < ::TEN ? 1 : pace / ::TEN;
}

auto PHOTO::RULER::ticks(
  Float from, Float length, Float scale, Float least) -> Vector<Tick> {
  Vector<Tick> made;
  if (scale <= 0.0f || length <= 0.0f) return made;
  const Integer pace = Integer(RULER::pace(scale, least));
  const Integer by = Integer(step(Whole(pace)));
  const Integer last = Integer(std::ceil(from + length / scale));
  Integer number = PICTURE::floored(Integer(std::floor(from)), pace) * pace;
  for (; number <= last; number += by)
    made.push_back(
      {(Float(number) - from) * scale, ::deep(number, pace), number});
  return made;
}
