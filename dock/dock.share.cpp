// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "dock.internal.hpp"

auto PHOTO::DOCK::share(const Vector<Want> &wants, Float room)
  -> Vector<Float> {
  Vector<Float> depths = even(wants, room);
  if (wants.size() <= GIVER) return depths;
  if (!open(wants[GIVER]) || !open(wants[TAKER])) return depths;
  const Float spare = depths[GIVER] - std::max(FLOOR, wants[GIVER].least);
  const Float lack = std::ceil(wants[TAKER].wanted) - depths[TAKER];
  const Float given = std::max(0.f, std::min(spare, lack));
  depths[GIVER] -= given;
  depths[TAKER] += given;
  return depths;
}
