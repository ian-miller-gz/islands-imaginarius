// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.hpp"

namespace PHOTO::VIEWS::TYPING::LIST {

constexpr STRING::Hot NAME = "fonts";
constexpr STRING::Hot FIELD = "fonts.sought", ROWS = "fonts.rows";
constexpr Whole MOST = 12;

struct Standing {
  String sought;
  Vector<String> found;
  PICTURE::Rule before;
  String tried;
  Flag whole = false;
};
auto standing() -> Standing &;

constexpr Float WIDE = 104.0f, DEEP = 22.0f;

auto sample(const String &family) -> STRING::Hot;

void draw(const Vector<String> &families);

void close();

void seek(GUI::Handle page);

void lay(GUI::Handle page);

}  // namespace PHOTO::VIEWS::TYPING::LIST
