// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../path.hpp"
#include "type.fonts.hpp"

namespace PHOTO::FONTS {

enum Align { LEFT, CENTRE, RIGHT };

struct Text {
  String words;
  double size = 48;
  double leading = 0;
  double tracking = 0;
  double wide = 0;
  Align align = LEFT;
};

struct Row {
  Whole from = 0, to = 0;
  double x = 0, y = 0, w = 0;
};

struct Laid {
  PATH::Path path;
  Vector<Row> rows;
  Vector<PATH::Point> stops;
  double rise = 0, fall = 0;
};

auto laid(const Text &text, const Font &font) -> Laid;

auto nearest(const Laid &laid, const String &words, PATH::Point at) -> Whole;

auto stop(const Laid &laid, const String &words, Whole byte) -> PATH::Point;

}  // namespace PHOTO::FONTS
