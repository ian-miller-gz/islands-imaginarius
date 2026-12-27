// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <numbers>

#include "recipe.blur.radial.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::LINES;
using RECIPE::RADIAL::Round;

constexpr double TURN = 2 * std::numbers::pi;

struct Polar {
  double radius = 0, turn = 0;
};

auto polar(const Round &round, const Spot &pixel) -> Polar {
  const Spot away{pixel.x - round.middle.x, pixel.y - round.middle.y};
  const double turn = RECIPE::RADIAL::turn(away);
  return {std::hypot(away.x, away.y), turn - std::round(turn - round.toward)};
}

auto cells(double radius) -> double { return std::ceil(::TURN * radius); }

auto ringed(Whole band) -> double {
  return ::cells(double(STRIP) * double(band + 1));
}

auto rayed(Whole band) -> double { return ::cells(std::exp2(double(band))); }

auto stem(const Spot &middle, double turn) -> Stem {
  return {middle, {std::cos(::TURN * turn), std::sin(::TURN * turn)}};
}

}  // namespace

auto PHOTO::RECIPE::RADIAL::turn(const Spot &away) -> double {
  return std::atan2(away.y, away.x) / ::TURN;
}

auto PHOTO::RECIPE::RADIAL::spun(const Round &round, double degrees) -> Way {
  const double part = degrees / 360.0;
  return {
    .middle = round.middle,
    .path = [=](const Spot &pixel) -> Path {
      const auto [radius, turn] = ::polar(round, pixel);
      const Whole band = Whole(radius / double(STRIP));
      const double cells = ::ringed(band);
      return {
        part * ::TURN * radius, band, radius, (turn - part / 2) * cells,
        (turn + part / 2) * cells};
    },
    .stem =
      [=](Whole band, Integer place) {
        return ::stem(round.middle, double(place) / ::ringed(band));
      },
    .step = [=](double share) -> Step {
      const double angle = part * ::TURN * share;
      return {std::cos(angle), std::sin(angle), {}};
    },
    .finer = 2};
}

auto PHOTO::RECIPE::RADIAL::zoomed(const Round &round, double part) -> Way {
  return {
    .middle = round.middle,
    .rays = true,
    .path = [=](const Spot &pixel) -> Path {
      const auto [radius, turn] = ::polar(round, pixel);
      const Whole band = Whole(std::ceil(std::log2(std::max(radius, 1.0))));
      return {
        part * radius, band, turn * ::rayed(band), (1 - part) * radius, radius};
    },
    .stem =
      [=](Whole band, Integer place) {
        return ::stem(round.middle, double(place) / ::rayed(band));
      },
    .step = [=](double share) -> Step {
      return {1 - part / 2 + part * share, 0, {}};
    },
    .finer = 2};
}
