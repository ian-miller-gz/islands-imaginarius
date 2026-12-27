// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.table.hpp"

#include <cstdint>

namespace {
using namespace PHOTO;
using RECIPE::TABLE::Table;

constexpr Float FULL = 255.0f;

auto held(Float value, Float most) -> Float {
  return value > 0.0f ? (value < most ? value : most) : 0.0f;
}

void traced(const Float *table, Float *plane) {
  for (Whole one = 0; one < PICTURE::SIDE * 4; ++one) {
    const Float place = ::held(plane[one] * ::FULL, ::FULL);
    const auto below = std::int32_t(place);
    const Float *at = table + below;
    plane[one] = at[0] + (place - Float(below)) * (at[1] - at[0]);
  }
}

}  // namespace

auto PHOTO::RECIPE::TABLE::table(const std::function<Float(Float)> &curve)
  -> Table {
  Table made;
  for (Whole one = 0; one < 256; ++one)
    made.at[one] = ::held(curve(Float(one) / ::FULL), 1.0f);
  made.at[256] = made.at[255];
  return made;
}

auto PHOTO::RECIPE::TABLE::point(Tables tables) -> PICTURE::Point {
  return [tables](PICTURE::Strip &strip) {
    ::traced(tables[0].at.data(), strip.red.data());
    ::traced(tables[1].at.data(), strip.green.data());
    ::traced(tables[2].at.data(), strip.blue.data());
  };
}

auto PHOTO::RECIPE::TABLE::point(const std::function<Float(Float)> &curve)
  -> PICTURE::Point {
  const Table one = table(curve);
  return point(Tables{one, one, one});
}
