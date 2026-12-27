// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.internal.hpp"

using namespace PHOTO;

auto PHOTO::FONTS::holds(const Font &font, const String &words) -> Flag {
  return std::ranges::all_of(words, [&](Char sign) {
    return sign == ' ' || glyph(font, Whole(sign)) > 0;
  });
}
