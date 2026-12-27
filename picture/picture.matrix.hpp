// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include <common.hpp>

namespace PHOTO::PICTURE {

struct Spot {
  double x = 0, y = 0;
  auto operator==(const Spot &) const -> Flag = default;
};

using Corners = std::array<Spot, 4>;

struct Matrix {
  std::array<double, 9> rows = {1, 0, 0, 0, 1, 0, 0, 0, 1};
};

enum Reading { NEAREST, BILINEAR, BICUBIC };

}  // namespace PHOTO::PICTURE
