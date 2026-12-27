// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.fonts.hpp"

namespace PHOTO::FONTS {

auto lowered(String text) -> String;

struct Kind {
  Whole weight = 400;
  Flag slanted = false;
};
auto kind(const String &style) -> Kind;

}  // namespace PHOTO::FONTS
