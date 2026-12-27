// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "../disk.hpp"
#include "type.font.hpp"
#include "type.tables.hpp"

namespace {
using namespace PHOTO;

constexpr Whole MOST = Whole{1} << 28;

}  // namespace

auto PHOTO::FONTS::opened(const Face &face) -> std::shared_ptr<const Font> {
  const Vector<TABLES::List> lists = TABLES::lists(face.path);
  if (face.index >= lists.size() || lists[face.index].start == NONE) return {};
  auto font = std::make_shared<Font>();
  if (DISK::read(face.path, font->bytes, ::MOST) != DISK::DONE) return {};
  const auto *bytes =
    reinterpret_cast<const unsigned char *>(font->bytes.data());
  if (!stbtt_InitFont(&font->info, bytes, int(lists[face.index].start)))
    return {};
  font->pairs = KERN::lookups(font->bytes, Whole(font->info.gpos));
  font->scale = double(stbtt_ScaleForMappingEmToPixels(&font->info, 1));
  return font;
}

auto PHOTO::FONTS::metre(const Font &font) -> Metre {
  int rise = 0, fall = 0, gap = 0;
  stbtt_GetFontVMetrics(&font.info, &rise, &fall, &gap);
  return {rise * font.scale, -fall * font.scale};
}

auto PHOTO::FONTS::glyph(const Font &font, Whole code) -> Integer {
  return stbtt_FindGlyphIndex(&font.info, int(code));
}

auto PHOTO::FONTS::advance(const Font &font, Integer glyph) -> double {
  int wide = 0;
  stbtt_GetGlyphHMetrics(&font.info, int(glyph), &wide, nullptr);
  return wide * font.scale;
}

auto PHOTO::FONTS::kern(const Font &font, Integer from, Integer to) -> double {
  if (!font.pairs.empty())
    return KERN::between(font.bytes, font.pairs, Whole(from), Whole(to)) *
           font.scale;
  if (font.info.kern == 0) return 0;
  return stbtt__GetGlyphKernInfoAdvance(&font.info, int(from), int(to)) *
         font.scale;
}
