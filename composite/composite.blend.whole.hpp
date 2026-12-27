// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.blend.each.hpp"

namespace PHOTO::COMPOSITE::BLEND {

struct Three {
  Float red = 0, green = 0, blue = 0;
};

[[gnu::always_inline]] constexpr auto lum(const Three &one) -> Float {
  return 0.30f * one.red + 0.59f * one.green + 0.11f * one.blue;
}

[[gnu::always_inline]] constexpr auto lowest(const Three &one) -> Float {
  return lesser(lesser(one.red, one.green), one.blue);
}

[[gnu::always_inline]] constexpr auto highest(const Three &one) -> Float {
  return greater(greater(one.red, one.green), one.blue);
}

[[gnu::always_inline]] constexpr auto sat(const Three &one) -> Float {
  return highest(one) - lowest(one);
}

[[gnu::always_inline]] constexpr auto relit(const Three &one, Float light)
  -> Three {
  const Float moved = light - lum(one);
  const Float low = lowest(one) + moved, high = highest(one) + moved;
  const Float up = light / greater(light - low, LEAST);
  const Float down = (1.0f - light) / greater(high - light, LEAST);
  const Float lifted = low < 0.0f ? up : 1.0f;
  const Float by = high > 1.0f ? down : lifted;
  const auto part = [&] [[gnu::always_inline]] (Float value) {
    return light + (value + moved - light) * by;
  };
  return {part(one.red), part(one.green), part(one.blue)};
}

[[gnu::always_inline]] constexpr auto spread(const Three &one, Float wide)
  -> Three {
  const Float least = lowest(one), width = highest(one) - least;
  const Float times = wide / greater(width, LEAST);
  const Float by = width > EDGE ? times : 0.0f;
  return {
    (one.red - least) * by, (one.green - least) * by, (one.blue - least) * by};
}

template <typename One>
void whole(const Strip &under, const Strip &top, Strip &made, One one) {
  const Float *r = under.red.data(), *red = top.red.data();
  const Float *g = under.green.data(), *green = top.green.data();
  const Float *b = under.blue.data(), *blue = top.blue.data();
  Float *to[] = {made.red.data(), made.green.data(), made.blue.data()};
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) {
    const Three laid =
      one({r[at], g[at], b[at]}, {red[at], green[at], blue[at]});
    to[0][at] = held(laid.red);
    to[1][at] = held(laid.green);
    to[2][at] = held(laid.blue);
  }
}

}  // namespace PHOTO::COMPOSITE::BLEND
