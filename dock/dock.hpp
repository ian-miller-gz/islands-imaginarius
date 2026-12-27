// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::DOCK {

constexpr Float HEAD = 24;
constexpr Float BAR = 8;
constexpr Float FLOOR = 276;
constexpr Whole TAKER = 1, GIVER = 2;

struct Want {
  Float share = 0, wanted = 0, least = HEAD;
  Flag folded = false;
  auto operator==(const Want &) const -> Flag = default;
};

auto share(const Vector<Want> &wants, Float room) -> Vector<Float>;

auto even(const Vector<Want> &wants, Float room) -> Vector<Float>;

auto pulled(const Vector<Want> &wants, Float room, Whole bar, Float by)
  -> Vector<Want>;

auto scrolled(Float gone, Float turns, Float wanted, Float room) -> Float;

}  // namespace PHOTO::DOCK
