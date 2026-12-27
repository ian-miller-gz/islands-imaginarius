// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "recipe.reader.internal.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Lane;
using RECIPE::Reader;

struct Step {
  Integer first = 0;
  Float part = 0;
};

auto stepped(Float at) -> Step {
  const Float first = std::floor(at - 0.5f);
  return {Integer(first), at - 0.5f - first};
}

auto keys(Float part) -> std::array<Float, 4> {
  const Float two = part * part, three = two * part;
  return {
    -0.5f * three + two - 0.5f * part, 1.5f * three - 2.5f * two + 1.0f,
    -1.5f * three + 2.0f * two + 0.5f * part, 0.5f * three - 0.5f * two};
}

auto held(Lane lane) -> Lane {
  const Float alpha = lane[3] < 1.0f ? lane[3] : 1.0f;
  const Lane none = {}, most = {alpha, alpha, alpha, alpha};
  const Lane one = lane > none ? lane : none;
  const Lane made = one < most ? one : most;
  return made > none ? made : none;
}

auto square(Reader &from, Whole coarser, PICTURE::Cell corner, Integer side)
  -> const Lane * {
  constexpr Integer SIDE = PICTURE::SIDE;
  const auto joined = [side](Integer at, Whole whole) {
    return at >= 0 && at + side <= Integer(whole) && at % SIDE <= SIDE - side;
  };
  const auto [w, h] = RECIPE::halved(from.place.size, coarser);
  if (!joined(corner.x, w) || !joined(corner.y, h)) return nullptr;
  return &RECIPE::pixel(from, coarser, corner.x, corner.y);
}

auto weighed(
  const Lane *row, const std::array<Float, 4> &across,
  const std::array<Float, 4> &down) -> Lane {
  Lane sum = {};
  for (Whole at = 0; at < 4; ++at, row += PICTURE::SIDE)
    sum += (row[0] * across[0] + row[1] * across[1] + row[2] * across[2] +
            row[3] * across[3]) *
           down[at];
  return sum;
}

}  // namespace

auto PHOTO::RECIPE::nearest(Reader &from, Float x, Float y) -> Lane {
  return pixel(from, 0, Integer(std::floor(x)), Integer(std::floor(y)));
}

auto PHOTO::RECIPE::linear(Reader &from, Whole coarser, Float x, Float y)
  -> Lane {
  const Float shrunk = 1.0f / Float(Whole{1} << coarser);
  const Step wide = ::stepped(x * shrunk), deep = ::stepped(y * shrunk);
  if (const Lane *all = ::square(from, coarser, {wide.first, deep.first}, 2)) {
    const Lane *under = all + PICTURE::SIDE;
    const Lane north = all[0] + (all[1] - all[0]) * wide.part;
    const Lane south = under[0] + (under[1] - under[0]) * wide.part;
    return north + (south - north) * deep.part;
  }
  const auto row = [&](Integer at) {
    const Lane west = pixel(from, coarser, wide.first, at);
    const Lane east = pixel(from, coarser, wide.first + 1, at);
    return west + (east - west) * wide.part;
  };
  const Lane north = row(deep.first), south = row(deep.first + 1);
  return north + (south - north) * deep.part;
}

auto PHOTO::RECIPE::cubic(Reader &from, Float x, Float y) -> Lane {
  const Step wide = ::stepped(x), deep = ::stepped(y);
  const auto across = ::keys(wide.part), down = ::keys(deep.part);
  if (const auto *all = ::square(from, 0, {wide.first - 1, deep.first - 1}, 4))
    return ::held(::weighed(all, across, down));
  Lane sum = {};
  for (Integer row = 0; row < 4; ++row) {
    Lane line = {};
    for (Integer at = 0; at < 4; ++at)
      line += pixel(from, 0, wide.first + at - 1, deep.first + row - 1) *
              across[Whole(at)];
    sum += line * down[Whole(row)];
  }
  return ::held(sum);
}
