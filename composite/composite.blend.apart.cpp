// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.blend.each.hpp"

namespace BLEND = PHOTO::COMPOSITE::BLEND;

void BLEND::difference(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return greater(b, s) - lesser(b, s);
  });
}

void BLEND::exclusion(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b + s - 2.0f * b * s;
  });
}

void BLEND::subtract(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b - s;
  });
}

void BLEND::divide(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    const Float parted = b / greater(s, LEAST);
    return s <= EDGE ? 1.0f : parted;
  });
}
