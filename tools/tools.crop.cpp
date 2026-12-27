// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.crop.hpp"

#include <algorithm>
#include <cmath>

using namespace PHOTO;

namespace {

auto side(double length) -> Whole {
  return Whole(std::max(std::round(length), 1.0));
}

}  // namespace

auto PHOTO::TOOLS::CROP::whole(PICTURE::Size size) -> Crop {
  const double w = double(size.w), h = double(size.h);
  return {{w / 2, h / 2}, w, h, 0};
}

auto PHOTO::TOOLS::CROP::box(const Crop &crop) -> HANDLES::Box {
  const RESAMPLE::Matrix lie =
    RESAMPLE::times(RESAMPLE::shift(crop.middle), RESAMPLE::turn(crop.angle));
  const double x = crop.w / 2, y = crop.h / 2;
  HANDLES::Box made{{{{-x, -y}, {x, -y}, {x, y}, {-x, y}}}, crop.middle};
  for (Spot &corner : made.corners) corner = RESAMPLE::at(lie, corner);
  return made;
}

auto PHOTO::TOOLS::CROP::fitted(const Crop &crop, PICTURE::Size size) -> Crop {
  const RESAMPLE::Matrix by = RESAMPLE::turn(crop.angle);
  const double w = double(size.w), h = double(size.h);
  const double x = std::abs(by.rows[0]), y = std::abs(by.rows[1]);
  const double most =
    std::min(w / (crop.w * x + crop.h * y), h / (crop.w * y + crop.h * x));
  return {{w / 2, h / 2}, crop.w * most, crop.h * most, crop.angle};
}

auto PHOTO::TOOLS::CROP::want(const Crop &crop) -> RESAMPLE::FRAMES::Want {
  const PICTURE::Size size{::side(crop.w), ::side(crop.h)};
  const Spot to{double(size.w) / 2, double(size.h) / 2};
  const RESAMPLE::Matrix back = RESAMPLE::times(
    RESAMPLE::turn(-crop.angle),
    RESAMPLE::shift({-crop.middle.x, -crop.middle.y}));
  return {size, RESAMPLE::times(RESAMPLE::shift(to), back)};
}
