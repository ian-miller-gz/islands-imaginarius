// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.pixel.hpp"

namespace PHOTO::RECIPE::PIXEL {

template <typename Act>
[[gnu::flatten]] void run(const Act &act, PICTURE::Strip &strip) {
  const Act own = act;
  for (Whole at = 0; at < COUNT; ++at) {
    const Three made = own({strip.red[at], strip.green[at], strip.blue[at]});
    strip.red[at] = made.red;
    strip.green[at] = made.green;
    strip.blue[at] = made.blue;
  }
}

template <typename Act>
auto point(Act act) -> PICTURE::Point {
  return [act](PICTURE::Strip &strip) { run(act, strip); };
}

}  // namespace PHOTO::RECIPE::PIXEL
