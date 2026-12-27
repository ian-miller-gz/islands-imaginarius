// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.focus.hpp"

namespace PHOTO::TOOLS::FOCUS {

inline auto byte(Float value) -> PICTURE::Channel {
  const Float held = value < 0.0f ? 0.0f : value;
  return PICTURE::Channel(
    (held > 1.0f ? 1.0f : held) * Float(PALETTE::WHOLE) + 0.5f);
}

void soften(RECIPE::Field &field, const Vector<Float> &weights);

template <typename Make>
auto tiled(Whole margin, const Make &make) -> PICTURE::Tile {
  constexpr Whole SIDE = PICTURE::SIDE;
  const Whole wide = SIDE + 2 * margin;
  PICTURE::Pixels made{};
  for (Whole at = 0; at < made.size(); ++at)
    made[at] = make((at / SIDE + margin) * wide + at % SIDE + margin);
  return PICTURE::tile(made);
}

}  // namespace PHOTO::TOOLS::FOCUS
