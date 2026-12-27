// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PHOTO;
namespace HSV = PHOTO::PALETTE::HSV;

constexpr Whole LONG = Whole(PHOTO::PALETTE::WHOLE) + 1;
constexpr Float MIDDLE = 0.5f;

auto hued(Whole, Whole y) -> PHOTO::PALETTE::Colour {
  const Float down = (Float(y) + ::MIDDLE) / Float(::LONG);
  return HSV::colour(
    {(1.0f - down) * HSV::ROUND, 1.0f, 1.0f}, PHOTO::PALETTE::WHOLE);
}

const Flag filed = VIEWS::MARKS::offer(
  VIEWS::MARKS::Picture{"mix.hues", 1, ::LONG, ::hued});

}  // namespace
