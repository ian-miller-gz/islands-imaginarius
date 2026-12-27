// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../views.hpp"

namespace {
using namespace PHOTO;
using PHOTO::PALETTE::Channel;
using PHOTO::PALETTE::Colour;
using PHOTO::PALETTE::WHOLE;
using VIEWS::MARKS::Picture;
namespace HSV = PHOTO::PALETTE::HSV;

constexpr Whole LONG = Whole(WHOLE) + 1;
constexpr Whole SQUARE = 5;
constexpr Float MIDDLE = 0.5f;
constexpr Channel PALE = 0xcc;

auto grown(Whole x, Whole) -> Colour {
  return {WHOLE, WHOLE, WHOLE, Channel(x)};
}

auto faded(Whole x, Whole) -> Colour {
  return {WHOLE, WHOLE, WHOLE, Channel(WHOLE - x)};
}

auto darkened(Whole, Whole y) -> Colour { return {0, 0, 0, Channel(y)}; }

auto hued(Whole x, Whole) -> Colour {
  const Float along = (Float(x) + ::MIDDLE) / Float(::LONG);
  return HSV::colour({along * HSV::ROUND, 1.0f, 1.0f}, WHOLE);
}

auto shifted(Whole x, Whole y) -> Colour {
  return ::hued((x + ::LONG / 2) % ::LONG, y);
}

auto strengthened(Whole x, Whole) -> Colour {
  const Float along = Float(x) / Float(::LONG - 1);
  return HSV::colour({0.0f, along, 0.5f + along / 2.0f}, WHOLE);
}

auto lightened(Whole x, Whole) -> Colour {
  return {Channel(x), Channel(x), Channel(x), WHOLE};
}

auto checkered(Whole x, Whole y) -> Colour {
  const Flag light = (x / ::SQUARE + y / ::SQUARE) % 2 == 0;
  const Channel grey = light ? WHOLE : ::PALE;
  return {grey, grey, grey, WHOLE};
}

auto crossed(Whole x, Whole y) -> Colour {
  const Float off = Float(y) - (1.0f - Float(x) / 37.0f) * 17.0f;
  return std::abs(off) < 1.2f ? Colour{216, 32, 32, WHOLE}
                              : Colour{WHOLE, WHOLE, WHOLE, WHOLE};
}

constexpr Picture PICTURES[] = {
  {"colour.fade", ::LONG, 1, ::faded},
  {"colour.shade", 1, ::LONG, ::darkened},
  {"colour.round", ::LONG, 1, ::hued},
  {"colour.growth", ::LONG, 1, ::grown},
  {"colour.shift", ::LONG, 1, ::shifted},
  {"colour.strength", ::LONG, 1, ::strengthened},
  {"colour.light", ::LONG, 1, ::lightened},
  {"colour.checker", 208, 20, ::checkered},
  {"colour.sample", 38, 18, ::checkered},
  {"colour.none", 38, 18, ::crossed}};

const Flag filed = [] {
  for (const Picture &picture : ::PICTURES)
    static_cast<void>(VIEWS::MARKS::offer(picture));
  return true;
}();

}  // namespace
