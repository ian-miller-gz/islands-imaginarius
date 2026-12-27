// SPDX-License-Identifier: AGPL-3.0-or-later
#include "options.hpp"

using namespace PHOTO;

auto PHOTO::VIEWS::OPTIONS::fitted(const SHEET::Sheet &sheet, Float room)
  -> SHEET::Frame {
  const auto fits = [&](Flag bars) {
    return SHEET::wide(sheet, bars, VIEWS::TEXT::said) <= room;
  };
  const Flag bars = fits(true);
  return {
    .wide = room, .line = true, .bars = bars, .brief = !bars && !fits(false)};
}
