// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "../cartridge.hpp"
#include "bake.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::Field;

constexpr Float FULL = PALETTE::WHOLE;

auto room(const Window &window) -> Size {
  return {
    Whole(window.to.x - window.from.x), Whole(window.to.y - window.from.y)};
}

auto byte(Float value) -> Channel {
  return Channel(std::clamp(value, 0.0f, 1.0f) * ::FULL + 0.5f);
}

}  // namespace

auto PHOTO::BAKE::empty(const Window &window, Whole level) -> Field {
  const auto [w, h] = ::room(window);
  Field made{window, level, {}, {}, {}, {}};
  for (Vector<Float> *plane : {&made.red, &made.green, &made.blue, &made.alpha})
    plane->resize(w * h);
  return made;
}

auto PHOTO::BAKE::tile(const Field &field, Cell corner) -> Tile {
  const Whole wide = ::room(field.window).w;
  const Whole x = Whole(corner.x - field.window.from.x);
  const Whole y = Whole(corner.y - field.window.from.y);
  Pixels made{};
  for (Whole at = 0; at < made.size(); ++at) {
    const Whole from = (y + at / SIDE) * wide + x + at % SIDE;
    const Float alpha = field.alpha[from];
    if (::byte(alpha) == 0) continue;
    made[at] = {
      ::byte(field.red[from] / alpha), ::byte(field.green[from] / alpha),
      ::byte(field.blue[from] / alpha), ::byte(alpha)};
  }
  return PICTURE::tile(made);
}
