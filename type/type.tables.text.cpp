// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.tables.hpp"

auto PHOTO::FONTS::TABLES::pairs(
  const Vector<Byte> &bytes, Whole from, Whole count) -> String {
  String text;
  for (Whole at = from; at + 1 < from + count; at += 2) {
    Whole code = two(bytes, at);
    if (code >= 0xD800 && code < 0xDC00 && at + 3 < from + count) {
      code = 0x10000 + ((code - 0xD800) << 10) + (two(bytes, at + 2) & 0x3FF);
      at += 2;
    }
    if (!UNICODE::control(code)) text += UNICODE::encode(code);
  }
  return text;
}

auto PHOTO::FONTS::TABLES::singles(
  const Vector<Byte> &bytes, Whole from, Whole count) -> String {
  String text;
  for (Whole at = from; at < std::min(from + count, bytes.size()); ++at)
    if (bytes[at] >= ' ' && bytes[at] <= '~') text += bytes[at];
  return text;
}
