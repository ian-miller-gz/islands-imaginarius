// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.crop.hpp"

using namespace PHOTO;

namespace {
using namespace PHOTO::TOOLS;
using CROP::Crop, PICTURE::Spot;

constexpr double NEAR = 1e-6, HUNDREDTHS = 100;

auto reach(const Crop &crop) -> Spot {
  const RESAMPLE::Matrix by = RESAMPLE::turn(crop.angle);
  const double x = std::abs(by.rows[0]), y = std::abs(by.rows[1]);
  return {(crop.w * x + crop.h * y) / 2, (crop.w * y + crop.h * x) / 2};
}

auto room(const Crop &crop, PICTURE::Size size) -> double {
  const auto [x, y] = ::reach(crop);
  const auto &[across, down] = crop.middle;
  return std::min(
    std::min(across, double(size.w) - across) / x,
    std::min(down, double(size.h) - down) / y);
}

auto within(double at, double reach, double most) -> double {
  return 2 * reach >= most ? most / 2 : std::clamp(at, reach, most - reach);
}

}  // namespace

auto PHOTO::TOOLS::CROP::largest(const Crop &crop, PICTURE::Size size) -> Flag {
  const Crop most = fitted(crop, size);
  return std::abs(most.w - crop.w) <= 1 && std::abs(most.h - crop.h) <= 1 &&
         std::abs(most.middle.x - crop.middle.x) <= 1 &&
         std::abs(most.middle.y - crop.middle.y) <= 1;
}

auto PHOTO::TOOLS::CROP::leaned(
  const Crop &start, double angle, PICTURE::Size size) -> Crop {
  Crop made = start;
  made.angle =
    std::clamp(std::round(angle * ::HUNDREDTHS) / ::HUNDREDTHS, -STEEP, STEEP);
  if (largest(start, size)) return even(fitted(made, size));
  if (::room(start, size) < 1 - ::NEAR) return even(made);
  const double by = std::min(::room(made, size), 1.0);
  made.w *= by;
  made.h *= by;
  return even(made);
}

auto PHOTO::TOOLS::CROP::shaped(
  const Crop &start, double ratio, PICTURE::Size size) -> Crop {
  Crop made = start;
  made.w = std::sqrt(start.w * start.h * ratio);
  made.h = made.w / ratio;
  const Flag inside = ::room(start, size) >= 1 - ::NEAR;
  if (largest(start, size)) return even(fitted(made, size));
  made = seated(made, size);
  return even(inside && ::room(made, size) < 1 ? fitted(made, size) : made);
}

auto PHOTO::TOOLS::CROP::slid(const Crop &start, Spot by, PICTURE::Size size)
  -> Crop {
  const Spot along = RESAMPLE::at(RESAMPLE::turn(start.angle), by);
  Crop made = start;
  made.middle.x -= along.x;
  made.middle.y -= along.y;
  const Flag inside = ::room(start, size) >= 1 - ::NEAR;
  return even(inside ? seated(made, size) : made);
}

auto PHOTO::TOOLS::CROP::seated(const Crop &crop, PICTURE::Size size) -> Crop {
  const auto [x, y] = ::reach(crop);
  Crop made = crop;
  made.middle = {
    ::within(crop.middle.x, x, double(size.w)),
    ::within(crop.middle.y, y, double(size.h))};
  return made;
}
