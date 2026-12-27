// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "type.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;

constexpr std::array<STRING::Hot, 14> SPARES = {
  "Noto Sans",          "DejaVu Sans",
  "Segoe UI",           "Arial",
  "Noto Sans CJK JP",   "Droid Sans Fallback",
  "Yu Gothic",          "Microsoft YaHei",
  "Malgun Gothic",      "Noto Sans Symbols",
  "Noto Sans Symbols2", "Noto Sans Symbols 2",
  "Segoe UI Symbol",    "Noto Sans Devanagari"};

}  // namespace

auto PHOTO::FONTS::spare(Whole code) -> std::shared_ptr<const Font> {
  if (plain() != nullptr && glyph(*plain(), code) != 0) return plain();
  const std::shared_ptr<const Book> all = book();
  for (const STRING::Hot family : ::SPARES)
    if (const Face *one = face(*all, family, ""))
      if (auto held = font(*one); held && glyph(*held, code) != 0) return held;
  return plain();
}
