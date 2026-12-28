// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.lab.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace {
using namespace PHOTO;

constexpr std::array<double, 3> WHITE = {0.9642, 1.0, 0.8249};
constexpr double ROWS[3][3] = {
  {3.1338561, -1.6168667, -0.4906146},
  {-0.9787684, 1.9161415, 0.0334540},
  {0.0719453, -0.2289914, 1.4052427}};

auto cubed(double part) -> double {
  constexpr double KNEE = 6.0 / 29.0;
  if (part > KNEE) return part * part * part;
  return 3.0 * KNEE * KNEE * (part - 4.0 / 29.0);
}

auto encoded(double light) -> PALETTE::Channel {
  const double held = std::clamp(light, 0.0, 1.0);
  const double bent = held <= 0.0031308
                        ? 12.92 * held
                        : 1.055 * std::pow(held, 1.0 / 2.4) - 0.055;
  return PALETTE::Channel(std::llround(bent * 255.0));
}

}  // namespace

auto PHOTO::PSD::lab(double light, double red, double yellow)
  -> PALETTE::Colour {
  const double middle = (light + 16.0) / 116.0;
  const std::array<double, 3> seen = {
    ::WHITE[0] * ::cubed(middle + red / 500.0), ::cubed(middle),
    ::WHITE[2] * ::cubed(middle - yellow / 200.0)};
  std::array<PALETTE::Channel, 3> made{};
  for (Whole lane = 0; lane < made.size(); ++lane) {
    double sum = 0;
    for (Whole one = 0; one < seen.size(); ++one)
      sum += ::ROWS[lane][one] * seen[one];
    made[lane] = ::encoded(sum);
  }
  return {made[0], made[1], made[2], PALETTE::WHOLE};
}
