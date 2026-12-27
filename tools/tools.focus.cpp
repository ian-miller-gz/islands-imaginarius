// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <utility>

#include "tools.focus.internal.hpp"

namespace {
using namespace PHOTO;
namespace BLUR = RECIPE::BLUR;

constexpr Float LEAST = 0.5f, MOST = 3.5f;

}  // namespace

void PHOTO::TOOLS::FOCUS::soften(
  RECIPE::Field &field, const Vector<Float> &weights) {
  BLUR::each(field, [&](BLUR::Plane &plane) {
    BLUR::across(plane, weights);
    BLUR::down(plane, weights);
  });
}

auto PHOTO::TOOLS::FOCUS::blurred(
  PICTURE::SEARCH::Reader reader, PICTURE::Size size, Float strength)
  -> Source {
  const Float sigma = ::LEAST + (::MOST - ::LEAST) * strength;
  return [reader = std::move(reader), size, weights = BLUR::weights(sigma)](
           Whole tile, const PICTURE::Tile &) {
    const Whole margin = weights.size();
    RECIPE::Field soft = around(reader, size, tile, margin);
    soften(soft, weights);
    return tiled(margin, [&](Whole at) -> PICTURE::Colour {
      const Float alpha = soft.alpha[at];
      if (byte(alpha) == 0) return {};
      return {
        byte(soft.red[at] / alpha), byte(soft.green[at] / alpha),
        byte(soft.blue[at] / alpha), byte(alpha)};
    });
  };
}
