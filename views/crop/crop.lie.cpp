// SPDX-License-Identifier: AGPL-3.0-or-later
#include "crop.hpp"

namespace {
using namespace PHOTO;
namespace CROPS = TOOLS::CROP;
}  // namespace

auto PHOTO::VIEWS::CROP::lie(const Stand &stand) -> CROPS::Lie {
  return {stand.seat, stand.crop.middle, stand.crop.angle};
}

auto PHOTO::VIEWS::CROP::seen(const Stand &stand) -> Crop {
  return {stand.seat, stand.crop.w, stand.crop.h, 0};
}

auto PHOTO::VIEWS::CROP::followed(const Stand &stand, const Crop &crop)
  -> Stand {
  const Flag whole = crop == CROPS::whole(act().size);
  return {
    crop, stand.shape,
    whole ? crop.middle : CROPS::above(lie(stand), crop.middle)};
}

auto PHOTO::VIEWS::CROP::GET::lie(Whole document) -> CROPS::Lie {
  if (document == 0 || document != act().document) return {};
  return CROP::lie(act().now);
}
