// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "export.jpeg.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::EXPORT;
using namespace PHOTO::EXPORT::JPEG;

constexpr Whole MARK = 0xFF, START = 0xD8, NAMED = 0xE0;
constexpr Whole DIVIDED = 0xDB, FRAME = 0xC0, CODED = 0xC4, AGAIN = 0xDD;
constexpr Whole SCAN = 0xDA, EIGHT = 8, FARTHEST = 65535;
constexpr STRING::Cold NAME{"JFIF\0\1\1\1", 8};

void byte(Vector<Byte> &bytes, Whole value) {
  bytes.push_back(std::bit_cast<Byte>(std::uint8_t(value)));
}

void pair(Vector<Byte> &bytes, Whole value) {
  ::byte(bytes, value >> ::EIGHT);
  ::byte(bytes, value);
}

void part(Vector<Byte> &file, Whole mark, const Vector<Byte> &bytes) {
  ::byte(file, ::MARK);
  ::byte(file, mark);
  ::pair(file, bytes.size() + 2);
  file.insert(file.end(), bytes.begin(), bytes.end());
}

void divided(
  Vector<Byte> &file, Whole number, const std::array<Byte, CELLS> &table) {
  Vector<Byte> bytes{Byte(number)};
  bytes.insert(bytes.end(), table.begin(), table.end());
  ::part(file, ::DIVIDED, bytes);
}

void coded(Vector<Byte> &file, Use use, Flag first) {
  const Listed &listed = JPEG::listed(use, first);
  Vector<Byte> bytes{Byte((first ? 0 : 0x10) + use)};
  for (const auto each : listed.counts) ::byte(bytes, each);
  for (const auto each : listed.symbols) ::byte(bytes, each);
  ::part(file, ::CODED, bytes);
}

auto framed(PICTURE::Size size, Flag halved) -> Vector<Byte> {
  Vector<Byte> bytes{Byte(::EIGHT)};
  ::pair(bytes, size.h);
  ::pair(bytes, size.w);
  for (const Whole each :
       {3, 1, halved ? 0x22 : 0x11, 0, 2, 0x11, 1, 3, 0x11, 1})
    ::byte(bytes, each);
  return bytes;
}

}  // namespace

auto PHOTO::EXPORT::JPEG::head(
  const Look &look, const Tables &tables, Flag halved) -> Vector<Byte> {
  Vector<Byte> file;
  ::pair(file, ::MARK << ::EIGHT | ::START);
  Vector<Byte> name(::NAME.begin(), ::NAME.end());
  const Whole dots =
    Whole(std::clamp(look.dots, 1.0f, Float(::FARTHEST)) + 0.5f);
  for (const Whole each : {dots, dots, Whole{}}) ::pair(name, each);
  ::part(file, ::NAMED, name);
  ::divided(file, 0, tables.light);
  ::divided(file, 1, tables.tint);
  ::part(file, ::FRAME, ::framed(look.size, halved));
  for (const Use use : {LIGHT, TINT})
    for (const Flag first : {true, false}) ::coded(file, use, first);
  const Whole side = halved ? 2 * SIDE : SIDE;
  Vector<Byte> again;
  ::pair(again, (look.size.w + side - 1) / side);
  ::part(file, ::AGAIN, again);
  ::part(file, ::SCAN, {3, 1, 0, 2, 0x11, 3, 0x11, 0, CELLS - 1, 0});
  return file;
}
