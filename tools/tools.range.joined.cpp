// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <utility>

#include "tools.range.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Channel;
using PICTURE::Colour;

constexpr Whole MOST = 64;
constexpr Float NEAR = 0.25f;

auto distance(Colour one, Colour other) -> Float {
  const auto apart = [](Channel here, Channel there) {
    return std::abs(int(here) - int(there));
  };
  return Float(
    std::max(
      {apart(one.red, other.red), apart(one.green, other.green),
       apart(one.blue, other.blue)}));
}

auto spanned(const Vector<Colour> &in, Colour one) -> Vector<Colour> {
  if (in.empty() || (in.size() == 1 && in.front() == one)) return {one};
  Colour low = one, high = one;
  for (const Colour other : in) {
    low = {
      std::min(low.red, other.red), std::min(low.green, other.green),
      std::min(low.blue, other.blue), PALETTE::WHOLE};
    high = {
      std::max(high.red, other.red), std::max(high.green, other.green),
      std::max(high.blue, other.blue), PALETTE::WHOLE};
  }
  return {low, high};
}

}  // namespace

auto PHOTO::TOOLS::RANGE::joined(
  Samples samples, Colour colour, Flag taken, Float fuzziness) -> Samples {
  colour.alpha = PALETTE::WHOLE;
  Vector<Colour> &out = samples.out;
  if (!taken) {
    samples.in = ::spanned(samples.in, colour);
    std::erase_if(out, [&](Colour one) {
      return ::distance(one, colour) <= fuzziness / 2.0f;
    });
    return samples;
  }
  const Flag stands = std::ranges::any_of(out, [&](Colour one) {
    return ::distance(one, colour) <= fuzziness * ::NEAR / 2.0f;
  });
  if (stands) return samples;
  if (out.size() == ::MOST) out.erase(out.begin());
  out.push_back(colour);
  return samples;
}
