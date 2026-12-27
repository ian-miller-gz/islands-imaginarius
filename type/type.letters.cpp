// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;

constexpr Whole TAB = '\t', SPACES = 4;

auto silent(Whole code) -> Flag {
  return UNICODE::control(code) || (code >= 0x200B && code <= 0x200F) ||
         (code >= 0x2028 && code <= 0x202E) || code == 0x2060 ||
         (code >= 0xFE00 && code <= 0xFE0F) || code == 0xFEFF;
}

void seat(
  Letter &letter, const std::shared_ptr<const Font> &own,
  const std::shared_ptr<const Font> &before) {
  for (const auto &font : {own, before}) {
    letter.font = font;
    letter.glyph = font ? glyph(*font, letter.code) : 0;
    if (letter.glyph != 0) return;
  }
  letter.font = spare(letter.code);
  if (letter.font == nullptr) letter.font = own;
  letter.glyph = glyph(*letter.font, letter.code);
}

}  // namespace

auto PHOTO::FONTS::space(Whole code) -> Flag {
  return code == ' ' || code == ::TAB || code == 0x3000 ||
         (code >= 0x2000 && code <= 0x200B && code != 0x2007);
}

auto PHOTO::FONTS::letters(const Text &text, const Font &font)
  -> Vector<Letter> {
  const std::shared_ptr<const Font> own(std::shared_ptr<void>(), &font);
  Vector<Letter> letters;
  const double gap = advance(font, glyph(font, ' ')) * text.size;
  for (Whole at = 0; at < text.words.size();) {
    Letter letter{.from = at};
    letter.code = UNICODE::decode(text.words, at);
    if (letter.code == ::TAB) letter.wide = gap * double(::SPACES);
    if (!::silent(letter.code)) {
      const Letter before = letters.empty() ? Letter{} : letters.back();
      ::seat(letter, own, before.font);
      letter.wide = advance(*letter.font, letter.glyph) * text.size;
      if (before.font == letter.font)
        letter.kern =
          kern(*letter.font, before.glyph, letter.glyph) * text.size;
    }
    letters.push_back(std::move(letter));
  }
  return letters;
}
