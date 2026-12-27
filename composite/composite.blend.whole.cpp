// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.blend.whole.hpp"

namespace BLEND = PHOTO::COMPOSITE::BLEND;

namespace {
using BLEND::Three;

[[gnu::always_inline]] constexpr auto picked(
  Flag first, const Three &one, const Three &other) -> Three {
  return {
    first ? one.red : other.red, first ? one.green : other.green,
    first ? one.blue : other.blue};
}

}  // namespace

void BLEND::darker(const Strip &under, const Strip &top, Strip &made) {
  whole(
    under, top, made,
    [] [[gnu::always_inline]] (const Three &b, const Three &s) {
      return ::picked(lum(s) < lum(b), s, b);
    });
}

void BLEND::lighter(const Strip &under, const Strip &top, Strip &made) {
  whole(
    under, top, made,
    [] [[gnu::always_inline]] (const Three &b, const Three &s) {
      return ::picked(lum(s) > lum(b), s, b);
    });
}

void BLEND::hue(const Strip &under, const Strip &top, Strip &made) {
  whole(
    under, top, made,
    [] [[gnu::always_inline]] (const Three &b, const Three &s) {
      return relit(spread(s, sat(b)), lum(b));
    });
}

void BLEND::saturation(const Strip &under, const Strip &top, Strip &made) {
  whole(
    under, top, made,
    [] [[gnu::always_inline]] (const Three &b, const Three &s) {
      return relit(spread(b, sat(s)), lum(b));
    });
}

void BLEND::colour(const Strip &under, const Strip &top, Strip &made) {
  whole(
    under, top, made,
    [] [[gnu::always_inline]] (const Three &b, const Three &s) {
      return relit(s, lum(b));
    });
}

void BLEND::luminosity(const Strip &under, const Strip &top, Strip &made) {
  whole(
    under, top, made,
    [] [[gnu::always_inline]] (const Three &b, const Three &s) {
      return relit(b, lum(s));
    });
}
