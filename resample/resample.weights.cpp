// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "resample.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

auto cubic(Float far) -> Float {
  if (far < 1) return (1.5f * far - 2.5f) * far * far + 1;
  return far < 2 ? ((-0.5f * far + 2.5f) * far - 4) * far + 2 : 0;
}

auto plain(Reading reading, Float part, Float *by) -> Whole {
  if (reading == PICTURE::BILINEAR) {
    by[0] = 1 - part;
    by[1] = part;
    return 2;
  }
  by[0] = ((-0.5f * part + 1) * part - 0.5f) * part;
  by[1] = (1.5f * part - 2.5f) * part * part + 1;
  by[2] = ((-1.5f * part + 2) * part + 0.5f) * part;
  by[3] = (0.5f * part - 0.5f) * part * part;
  return 4;
}

auto wide(Reading reading, double place, double width, Float *by) -> Taps {
  const Flag smooth = reading == PICTURE::BICUBIC;
  const double reach = width * (smooth ? 2 : 1);
  const Integer first = Integer(std::floor(place - reach)) + 1;
  const Whole count = Whole(Integer(std::ceil(place + reach)) - first);
  Float sum = 0;
  for (Whole one = 0; one < count; ++one) {
    const Float far =
      Float(std::abs(double(first + Integer(one)) - place) / width);
    by[one] = smooth ? ::cubic(far) : std::max(1 - far, 0.0f);
    sum += by[one];
  }
  for (Whole one = 0; one < count; ++one) by[one] /= sum;
  return {first, count};
}

}  // namespace

auto PHOTO::RESAMPLE::weigh(
  Reading reading, double place, double width, Float *by) -> Taps {
  if (reading == PICTURE::NEAREST) {
    by[0] = 1;
    return {Integer(std::floor(place + 0.5)), 1};
  }
  if (width > 1) return ::wide(reading, place, width, by);
  const double west = std::floor(place);
  const Whole count = ::plain(reading, Float(place - west), by);
  return {Integer(west) - (count == 4 ? 1 : 0), count};
}
