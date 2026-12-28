// SPDX-License-Identifier: AGPL-3.0-or-later
#include "ruler.hpp"

#include <cmath>

#include "../picture.hpp"

namespace {
using namespace PHOTO;
using RULER::Tick;

constexpr Whole TEN = 10, FURTHEST = 10'000'000;
constexpr Whole FACTORS[] = {1, 2, 5};

auto deep(Wide number, Wide pace) -> Whole {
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

auto PHOTO::RULER::ticks(Float from, Float length, Float scale, Float least)
  -> Vector<Tick> {
  Vector<Tick> made;
  if (scale <= 0.0f || length <= 0.0f) return made;
  const Wide pace = Wide(RULER::pace(scale, least));
  const Wide by = Wide(step(Whole(pace)));
  const Wide last = Wide(std::ceil(from + length / scale));
  Wide number = PICTURE::floored(Wide(std::floor(from)), pace) * pace;
  for (; number <= last; number += by)
    made.push_back(
      {(Float(number) - from) * scale, ::deep(number, pace), number});
  return made;
}
