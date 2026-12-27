// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.blend.each.hpp"

namespace BLEND = PHOTO::COMPOSITE::BLEND;

void BLEND::lighten(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return greater(b, s);
  });
}

void BLEND::screen(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b + s - b * s;
  });
}

void BLEND::dodge(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return dodged(b, s);
  });
}

void BLEND::add(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b + s;
  });
}
