// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"

namespace PHOTO::PSD {

constexpr STRING::Hot SIGN = "8BPS", MARK = "8BIM";

constexpr Wide ALPHA = -1, VEIL = -2;
constexpr Whole COLOURS = 3;

enum Mode { GREY = 1, INDEXED = 2, RGB = 3, CMYK = 4 };

enum Method { PLAIN, RUNS, ZIP, STEPS };

enum Marks { KEPT = 1, HIDDEN = 2, KNOWN = 8, BARE = 16 };

enum Veiled { IDLE = 2, TURNED = 4, THINNED = 16 };

enum Locks : Word { CLEAR = 1, PAINT = 2, PLACE = 4, ALL = 0x80000000 };

enum Section { OPENED = 1, FOLDED = 2, BOTTOM = 3 };

enum Resource {
  RESOLUTION = 1005,
  NAMES = 1006,
  AIMED = 1024,
  GUIDES = 1032,
  WIDENAMES = 1045,
  VERSION = 1057
};
constexpr Whole GUIDED = 32;

}  // namespace PHOTO::PSD
