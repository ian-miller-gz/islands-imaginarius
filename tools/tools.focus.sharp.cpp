// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <utility>

#include "tools.focus.internal.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float SHARP = 1.0f;
constexpr Float MOST = 2.0f;
constexpr Float ROOM = 8 / Float(PALETTE::WHOLE);

struct Sharpening {
  const Field &from, &soft;
  Whole wide = 0;
  Float amount = 0;
  static auto straight(
    const Field &field, Vector<Float> Field::*plane, Whole at) -> Float {
    const Float alpha = field.alpha[at];
    return alpha > 0.0f ? (field.*plane)[at] / alpha : 0.0f;
  }
  auto operator()(Vector<Float> Field::*plane, Whole at) const -> Float {
    const Float here = straight(from, plane, at);
    Float low = here, high = here;
    for (Whole each = 0; each < 9; ++each) {
      const Whole one = at + (each / 3) * wide + each % 3 - wide - 1;
      if (from.alpha[one] <= 0.0f) continue;
      const Float near = straight(from, plane, one);
      low = near < low ? near : low;
      high = near > high ? near : high;
    }
    const Float made = here + amount * (here - straight(soft, plane, at));
    if (made < low - ::ROOM) return low - ::ROOM;
    return made > high + ::ROOM ? high + ::ROOM : made;
  }
};

}  // namespace

auto PHOTO::TOOLS::FOCUS::sharpened(
  PICTURE::SEARCH::Reader reader, PICTURE::Size size, Float strength)
  -> Source {
  return [reader = std::move(reader), size, amount = ::MOST * strength,
          weights = RECIPE::BLUR::weights(::SHARP)](
           Whole tile, const PICTURE::Tile &) {
    const Whole margin = weights.size();
    const Field from = around(reader, size, tile, margin);
    Field soft = from;
    soften(soft, weights);
    const ::Sharpening act{from, soft, PICTURE::SIDE + 2 * margin, amount};
    return tiled(margin, [&](Whole at) -> PICTURE::Colour {
      if (from.alpha[at] <= 0.0f) return {};
      return {
        byte(act(&Field::red, at)), byte(act(&Field::green, at)),
        byte(act(&Field::blue, at)), byte(from.alpha[at])};
    });
  };
}
