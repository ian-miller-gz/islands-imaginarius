// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "type.sampled.hpp"

namespace {
constexpr double SIZE = 15, BASELINE = 16;
constexpr Byte WHITE = Byte(0xff);
}  // namespace

auto PHOTO::VIEWS::TYPING::sampled(
  const FONTS::Face &face, const String &words, PICTURE::Size size,
  double scale) -> Vector<Byte> {
  Vector<Byte> pixels(size.w * size.h * 4, ::WHITE);
  Vector<Float> rows(size.w * size.h);
  if (const auto font = FONTS::font(face); font && FONTS::holds(*font, words)) {
    const FONTS::Text text{
      .words = words, .size = ::SIZE * scale, .align = FONTS::RIGHT};
    const PATH::Turn turn{
      .e = double(size.w) - 2, .f = std::round(::BASELINE * scale)};
    PATH::cover(
      PATH::edges(
        PATH::flat(PATH::turned(FONTS::laid(text, *font).path, turn))),
      PATH::NONZERO, {{0, 0}, {Integer(size.w), Integer(size.h)}}, true, rows);
  }
  for (Whole at = 0; at < rows.size(); ++at)
    pixels[at * 4 + 3] = Byte(std::lround(rows[at] * 255));
  return pixels;
}
