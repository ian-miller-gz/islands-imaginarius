// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "export.png.internal.hpp"

using namespace PHOTO;
using namespace PHOTO::EXPORT;
using PICTURE::Colour;

auto PHOTO::EXPORT::PNG::indexed(
  const Colour *row, Whole wide, const Vector<Colour> &all) -> Vector<Byte> {
  Vector<Byte> bytes(wide);
  for (Whole x = 0; x < wide; ++x) {
    if (x > 0 && row[x] == row[x - 1]) {
      bytes[x] = bytes[x - 1];
      continue;
    }
    const auto at = std::ranges::lower_bound(all, plain(row[x]), before);
    bytes[x] = std::bit_cast<Byte>(uint8_t(at - all.begin()));
  }
  return bytes;
}
