// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;

constexpr double LEADING = 1.2, THOUSAND = 1000;

struct Setting {
  const Text &text;
  Vector<Letter> letters;
  double tracking = 0, step = 0;
  Laid laid;
};

auto start(const Text &text, double breadth) -> double {
  return (text.wide - breadth) * double(text.align) / 2;
}

auto byte(const Setting &setting, Whole letter) -> Whole {
  return letter < setting.letters.size() ? setting.letters[letter].from
                                         : setting.text.words.size();
}

void set(Setting &setting, Span span) {
  Laid &laid = setting.laid;
  const double wide = breadth(setting.letters, span, setting.tracking);
  const double top = setting.text.wide > 0 ? laid.rise : 0;
  const Row row{
    ::byte(setting, span.from), ::byte(setting, span.to),
    ::start(setting.text, wide), top + setting.step * double(laid.rows.size()),
    wide};
  PATH::Point pen{row.x, row.y};
  for (Whole at = span.from; at < span.to; ++at) {
    const Letter &letter = setting.letters[at];
    if (at > span.from) pen.x += letter.kern;
    laid.stops.push_back(pen);
    if (letter.font != nullptr)
      draw(*letter.font, letter.glyph, pen, setting.text.size, laid.path);
    pen.x += letter.wide + setting.tracking;
  }
  const Flag ended = span.to == setting.letters.size();
  if (ended || setting.letters[span.to].code == '\n') laid.stops.push_back(pen);
  laid.rows.push_back(row);
}

}  // namespace

auto PHOTO::FONTS::laid(const Text &text, const Font &font) -> Laid {
  ::Setting setting{text, letters(text, font)};
  setting.tracking = text.tracking * text.size / ::THOUSAND;
  setting.step = text.leading > 0 ? text.leading : ::LEADING * text.size;
  const Metre one = metre(font);
  setting.laid.rise = one.rise * text.size;
  setting.laid.fall = one.fall * text.size;
  for (const Span span : wrapped(setting.letters, text.wide, setting.tracking))
    ::set(setting, span);
  return std::move(setting.laid);
}
