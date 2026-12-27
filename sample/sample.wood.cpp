// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SAMPLE;

struct Row {
  Float bank = 0, pace = 0, low = 0, spread = 0, tall = 0;
  Integer seed = 0;
};
constexpr Row FAR = {0, 0.0065f, 0.004f, 0.012f, 0, 31};
constexpr Row STOOD[] = {
  {0.900f, 0.020f, 0.060f, 0.050f, 0.24f, 77},
  {0.960f, 0.031f, 0.075f, 0.065f, 0.44f, 113}};
constexpr Float MIDDLE = 0.62f;
constexpr Float SUNK = 0.22f;
constexpr Float WIDEST = 1.5f;

auto near(Float x, Float wide) -> Float {
  const Float part = x / wide;
  const Float side =
    part < ::MIDDLE ? part / ::MIDDLE : (1.0f - part) / (1.0f - ::MIDDLE);
  return 1.0f - std::clamp(side, 0.0f, 1.0f);
}

auto bank(const Row &row, Float x, Float wide) -> Float {
  const Float rough = 0.012f * cloudy(x * 60.0f, 3.0f);
  return row.bank + rough + ::SUNK * eased(0.75f, 0.10f, near(x, wide));
}

auto grown(const Row &row, Integer number, Float wide) -> Tree {
  const Float x = (Float(number) + chance(number, row.seed)) * row.pace;
  const Float more = std::pow(near(x, wide), 2.4f) *
                     (0.35f + 0.65f * chance(row.seed + 2, number));
  const Float tall =
    row.low + row.spread * chance(number, row.seed + 1) + row.tall * more;
  return {x, -tall, tall};
}

void shadowed(Vector<Float> &tops, const Tree &tree, Float high) {
  const Float reach = tree.tall * SLIM * ::WIDEST;
  const Float last = Float(tops.size());
  const auto held = [&](Float x) {
    return Whole(std::clamp(x * high, 0.0f, last));
  };
  for (Whole x = held(tree.x - reach); x < held(tree.x + reach); ++x)
    tops[x] = std::min(
      tops[x], tree.y + std::abs((Float(x) + 0.5f) / high - tree.x) / SLIM);
}

}  // namespace

auto PHOTO::SAMPLE::wooded(Float x, Float wide) -> Float {
  const Integer near = Integer(std::floor(x / ::FAR.pace));
  Float tall = 0.0f;
  for (Integer one = near - REACH; one <= near + REACH; ++one) {
    const Tree tree = ::grown(::FAR, one, wide);
    tall = std::max(tall, tree.tall - std::abs(x - tree.x) / SLIM);
  }
  return tall;
}

auto PHOTO::SAMPLE::wood(Whole row, PICTURE::Size size) -> Wood {
  const Row &one = ::STOOD[row];
  const Float high = Float(size.h), wide = Float(size.w) / high;
  Wood wood{
    .pace = one.pace, .trees = {}, .banks = Vector<Float>(size.w), .tops = {}};
  for (Whole x = 0; x < size.w; ++x)
    wood.banks[x] = ::bank(one, (Float(x) + 0.5f) / high, wide);
  wood.tops = wood.banks;
  const Integer last = Integer(wide / one.pace) + REACH;
  for (Integer number = -REACH; number <= last; ++number) {
    Tree tree = ::grown(one, number, wide);
    tree.y += ::bank(one, tree.x, wide);
    ::shadowed(wood.tops, tree, high);
    wood.trees.push_back(tree);
  }
  return wood;
}
