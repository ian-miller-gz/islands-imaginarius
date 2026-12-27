// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.blend.each.hpp"

namespace BLEND = PHOTO::COMPOSITE::BLEND;

void BLEND::darken(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return lesser(b, s);
  });
}

void BLEND::multiply(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b * s;
  });
}

void BLEND::burn(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return burned(b, s);
  });
}

void BLEND::linearburn(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b + s - 1.0f;
  });
}
