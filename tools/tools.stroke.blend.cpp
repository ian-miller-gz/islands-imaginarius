// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2", "no-trapping-math")
#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using Deep = std::uint32_t;

constexpr Deep WHOLE = 65535, HALF = 32768;

inline auto shared(Deep value) -> Deep {
  const Deep more = value + HALF;
  return (more + (more >> 16)) >> 16;
}

}  // namespace

void PHOTO::TOOLS::STROKE::blend(
  Depth *depths, const Float *parts, const Leg &leg) {
  const Float full = leg.flow * Float(::WHOLE);
  Deep added[PICTURE::SIDE];
  for (Whole each = 0; each < PICTURE::SIDE; ++each)
    added[each] = Deep(std::int32_t(parts[each] * full + 0.5f));
  if (leg.swept)
    for (Whole each = 0; each < PICTURE::SIDE; ++each) {
      const Deep old = depths[each];
      depths[each] = Depth(old > added[each] ? old : added[each]);
    }
  else
    for (Whole each = 0; each < PICTURE::SIDE; ++each) {
      const Deep old = depths[each];
      depths[each] = Depth(old + ::shared((::WHOLE - old) * added[each]));
    }
}
