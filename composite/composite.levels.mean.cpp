// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "composite.levels.mean.hpp"

#include <array>
#include <cstdint>
#include <cstring>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole HALF = SIDE / 2, CHANNELS = sizeof(Colour);
using Bits = std::uint32_t;
constexpr Bits LOW = 0xff;
constexpr Float ROUND = 0.5f + 0.0001f;

struct Planes {
  alignas(32) std::array<std::array<Float, SIDE>, CHANNELS> all{};
};

void added(Planes &planes, const Colour *from) {
  std::array<Bits, SIDE> row;
  std::memcpy(row.data(), from, sizeof(row));
  auto &[red, green, blue, alpha] = planes.all;
  for (Whole x = 0; x < SIDE; ++x) {
    const Float by = Float(int(row[x] >> 24));
    red[x] += Float(int(row[x] & LOW)) * by;
    green[x] += Float(int(row[x] >> 8 & LOW)) * by;
    blue[x] += Float(int(row[x] >> 16 & LOW)) * by;
    alpha[x] += by;
  }
}

}  // namespace

void PHOTO::COMPOSITE::meant(const Pair &pair, Colour *to) {
  std::array<Channel, CHANNELS * SIDE> one, other;
  std::array<std::uint16_t, CHANNELS * SIDE> sums;
  std::memcpy(one.data(), pair.upper, one.size());
  std::memcpy(other.data(), pair.lower, other.size());
  for (Whole at = 0; at < sums.size(); ++at)
    sums[at] = std::uint16_t(one[at] + other[at] + 1);
  std::array<Channel, CHANNELS * HALF> made;
  for (Whole x = 0; x < HALF; ++x)
    for (Whole at = 0; at < CHANNELS; ++at)
      made[x * CHANNELS + at] = Channel(
        (sums[2 * x * CHANNELS + at] + sums[(2 * x + 1) * CHANNELS + at]) >> 2);
  std::memcpy(to, made.data(), made.size());
}

void PHOTO::COMPOSITE::weighed(const Pair &pair, Colour *to) {
  Planes planes;
  ::added(planes, pair.upper);
  ::added(planes, pair.lower);
  const auto &[red, green, blue, alpha] = planes.all;
  std::array<Bits, HALF> made;
  for (Whole x = 0; x < HALF; ++x) {
    const Float sum = alpha[2 * x] + alpha[2 * x + 1];
    const Float by = 1.0f / (sum > 0.0f ? sum : 1.0f);
    const auto mean = [&](const std::array<Float, SIDE> &plane) {
      const Float both = plane[2 * x] + plane[2 * x + 1];
      return Bits(int(both * by + ROUND));
    };
    const Bits whole = Bits(int((sum + 2.0f) * 0.25f));
    const Bits one =
      mean(red) | mean(green) << 8 | mean(blue) << 16 | whole << 24;
    made[x] = one & (whole == 0 ? Bits{0} : ~Bits{0});
  }
  std::memcpy(to, made.data(), sizeof(made));
}
