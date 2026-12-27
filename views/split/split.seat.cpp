// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.seat.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO::VIEWS;
using ROOM::Box;

auto most(const Box &whole) -> Float {
  return std::floor(whole.h - SPLIT::BAR - SPLIT::SHALLOW);
}

}  // namespace

auto PHOTO::VIEWS::SPLIT::roomy(const Box &whole) -> Flag {
  return ::most(whole) >= SHALLOW;
}

auto PHOTO::VIEWS::SPLIT::asked(const Box &whole, Float share) -> Float {
  const Float deep = std::round(share * whole.h);
  if (!roomy(whole) || !(deep >= SHALLOW)) return 0.0f;
  return std::min(deep, ::most(whole));
}

auto PHOTO::VIEWS::SPLIT::held(const Box &whole, Float share) -> Float {
  if (!roomy(whole)) return 0.0f;
  return std::clamp(std::round(share * whole.h), SHALLOW, ::most(whole));
}

auto PHOTO::VIEWS::SPLIT::parted(const Box &whole, Float deep, Flag headed)
  -> Parts {
  if (!headed) return {.upper = whole};
  const Float foot = whole.y + whole.h;
  const Float bar = std::max(foot - deep - BAR, whole.y);
  return {
    {whole.x, whole.y, whole.w, bar - whole.y},
    {whole.x, bar, whole.w, BAR},
    {whole.x, foot - deep, whole.w, deep}};
}

auto PHOTO::VIEWS::SPLIT::body(const Box &region, Flag headed) -> Box {
  const Float head = headed ? HEAD : 0.0f;
  return {region.x, region.y + head, region.w, std::max(region.h - head, 0.0f)};
}
