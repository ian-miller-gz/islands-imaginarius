// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "recipe.hpp"

namespace PHOTO::RECIPE {

using Lane [[gnu::vector_size(16)]] = Float;
using Lanes = std::array<Lane, PICTURE::SIDE * PICTURE::SIDE>;

struct Reader {
  struct Held {
    Whole coarser = NONE, tile = NONE;
    std::unique_ptr<Lanes> lanes;
  };
  Place place;
  std::function<void(Whole coarser, Whole tile, Lanes &to)> fetch;
  std::array<Held, 64> held;
};

void read(
  Reader &reader, Whole coarser, const PICTURE::Window &window, Field &to);

auto nearest(Reader &reader, Float x, Float y) -> Lane;
auto linear(Reader &reader, Whole coarser, Float x, Float y) -> Lane;
auto cubic(Reader &reader, Float x, Float y) -> Lane;

}  // namespace PHOTO::RECIPE
