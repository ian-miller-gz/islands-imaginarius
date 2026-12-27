// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.hpp"

namespace PHOTO::FONTS {

auto plain() -> const std::shared_ptr<const Font> &;

auto spare(Whole code) -> std::shared_ptr<const Font>;

auto opened(const Face &face) -> std::shared_ptr<const Font>;

struct Metre {
  double rise = 0, fall = 0;
};
auto metre(const Font &font) -> Metre;

auto glyph(const Font &font, Whole code) -> Integer;

auto advance(const Font &font, Integer glyph) -> double;

auto kern(const Font &font, Integer from, Integer to) -> double;

void draw(
  const Font &font, Integer glyph, PATH::Point at, double size,
  PATH::Path &path);

void join(PATH::Path &path);

struct Letter {
  Whole from = 0;
  Whole code = 0;
  std::shared_ptr<const Font> font;
  Integer glyph = 0;
  double wide = 0;
  double kern = 0;
};

auto letters(const Text &text, const Font &font) -> Vector<Letter>;

struct Span {
  Whole from = 0, to = 0;
};

auto space(Whole code) -> Flag;

auto wrapped(const Vector<Letter> &letters, double wide, double tracking)
  -> Vector<Span>;

auto breadth(const Vector<Letter> &letters, Span row, double tracking)
  -> double;

}  // namespace PHOTO::FONTS
