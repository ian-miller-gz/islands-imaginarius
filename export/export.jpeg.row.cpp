// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <utility>

#include "export.jpeg.internal.hpp"

namespace {
using namespace PHOTO::EXPORT;
using namespace PHOTO::EXPORT::JPEG;
using PHOTO::PICTURE::Colour;
using Shares = std::array<Float, CELLS>;

constexpr std::uint8_t MARK = 0xFF, AGAIN = 0xD0, MARKS = 8;

auto shared(const std::array<Byte, CELLS> &table) -> Shares {
  Shares shares{};
  for (Whole step = 0; step < CELLS; ++step)
    shares[turned()[step]] = 1.0f / Float(std::uint8_t(table[step]));
  return shares;
}

struct Coder {
  Bits bits;
  Shares light, tint;
  std::array<std::int32_t, 3> last{};
};

void laid(Coder &coder, const Float *from, Whole wide, Whole plane) {
  Cells cells;
  cosine(from, wide, plane == 0 ? coder.light : coder.tint, cells);
  block(coder.bits, cells, plane == 0 ? LIGHT : TINT, coder.last[plane]);
}

}  // namespace

auto PHOTO::EXPORT::JPEG::row(
  const Look &look, const Tables &tables, Flag halved, const Colour *from,
  Whole rows, Whole number) -> Vector<Byte> {
  const Planes made = planes(from, look.size.w, rows, halved);
  ::Coder coder{{}, ::shared(tables.light), ::shared(tables.tint)};
  coder.bits.made.reserve(made.wide * SIDE);
  for (Whole x = 0; x < made.tinted; x += SIDE) {
    const Float *light = made.light.data() + (halved ? 2 * x : x);
    ::laid(coder, light, made.wide, 0);
    if (halved)
      for (const Whole at : {SIDE, SIDE * made.wide, SIDE * made.wide + SIDE})
        ::laid(coder, light + at, made.wide, 0);
    ::laid(coder, made.blue.data() + x, made.tinted, 1);
    ::laid(coder, made.red.data() + x, made.tinted, 2);
  }
  close(coder.bits);
  const Whole side = halved ? 2 * SIDE : SIDE;
  if ((number + 1) * side >= look.size.h) return std::move(coder.bits.made);
  coder.bits.made.push_back(std::bit_cast<Byte>(::MARK));
  coder.bits.made.push_back(
    std::bit_cast<Byte>(std::uint8_t(::AGAIN + number % ::MARKS)));
  return std::move(coder.bits.made);
}
