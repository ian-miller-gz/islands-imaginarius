// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.head.internal.hpp"

namespace {
using namespace PHOTO::CONVERT::HEAD;

constexpr Whole TWO = 2, MARK = 0xFF, PLAIN = 0xE0, SEEN = 0xE1;
constexpr Whole HIGH = 1, WIDE = 3;

constexpr Whole ALONE = 0x01, AGAIN = 0xD0, SEVEN = 7;
constexpr Whole ENDED = 0xD9, SCANNED = 0xDA;

auto framed(Whole mark) -> Flag {
  return mark >= 0xC0 && mark <= 0xCF && mark != 0xC4 && mark != 0xC8 &&
         mark != 0xCC;
}

auto alone(Whole mark) -> Flag {
  return mark == ::ALONE || (mark >= ::AGAIN && mark <= ::AGAIN + ::SEVEN);
}

auto marked(const Reader &file, Whole at) -> Whole {
  if (file.number(at, 1) != ::MARK) return file.bytes.size();
  while (file.number(at, 1) == ::MARK) ++at;
  return at;
}

struct Told {
  Exif exif;
  Float dots = 0.0f;
};

void told(Whole mark, const Reader &part, Told &told) {
  if (mark == ::PLAIN && told.dots == 0.0f) told.dots = jfif(part);
  if (mark != ::SEEN) return;
  const Exif found = exif(part);
  if (told.exif.turn == 1) told.exif.turn = found.turn;
  if (told.exif.dots == 0.0f) told.exif.dots = found.dots;
}

auto sides(const Reader &part, const Told &told) -> Head {
  const auto h = part.number(::HIGH, ::TWO), w = part.number(::WIDE, ::TWO);
  if (!w) return {};
  const Float stated = told.dots == 0.0f ? told.exif.dots : told.dots;
  return {JPEG, *w, *h, told.exif.turn, dots(stated)};
}

}  // namespace

auto PHOTO::CONVERT::HEAD::jpeg(const Reader &file) -> Head {
  const Reader all{file.bytes, true};
  Told told;
  for (Whole at = ::marked(all, ::TWO); at < all.bytes.size();) {
    const Whole mark = *all.number(at++, 1);
    if (mark == ::ENDED || mark == ::SCANNED) return {};
    if (!::alone(mark)) {
      const Whole length = all.number(at, ::TWO).value_or(0);
      if (length < ::TWO) return {};
      const Reader part = all.from(at + ::TWO, length - ::TWO);
      if (::framed(mark)) return ::sides(part, told);
      ::told(mark, part, told);
      at += length;
    }
    at = ::marked(all, at);
  }
  return {};
}
