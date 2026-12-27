// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.warp.hpp"

namespace PHOTO::RECIPE {

inline void put(Field &to, Whole at, const Lane &lane) {
  to.red[at] = lane[0];
  to.green[at] = lane[1];
  to.blue[at] = lane[2];
  to.alpha[at] = lane[3];
}

template <class Act>
void swept(Field &to, const Act &act) {
  Whole at = 0;
  for (Integer y = to.window.from.y; y < to.window.to.y; ++y)
    for (Integer x = to.window.from.x; x < to.window.to.x; ++x, ++at)
      put(to, at, act(x, y));
}

}  // namespace PHOTO::RECIPE
