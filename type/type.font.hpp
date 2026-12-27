// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.internal.hpp"
#include "type.kern.hpp"
#include "vendor/truetype.hpp"

struct PHOTO::FONTS::Font {
  Vector<Byte> bytes;
  stbtt_fontinfo info = {};
  double scale = 0;
  KERN::Lookups pairs;
};
