// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "export.jpeg.internal.hpp"

namespace {
using namespace PHOTO::EXPORT::JPEG;
using Natural = std::array<std::uint8_t, CELLS>;

constexpr Natural BRIGHT{
  16, 11, 10, 16, 24,  40,  51,  61,  12, 12, 14, 19, 26,  58,  60,  55,
  14, 13, 16, 24, 40,  57,  69,  56,  14, 17, 22, 29, 51,  87,  80,  62,
  18, 22, 37, 56, 68,  109, 103, 77,  24, 35, 55, 64, 81,  104, 113, 92,
  49, 64, 78, 87, 103, 121, 120, 101, 72, 92, 95, 98, 112, 100, 103, 99};
constexpr Whole FLAT = 99, HALF = 50, HUNDRED = 100, MOST = 255;

constexpr auto dull() -> Natural {
  constexpr std::uint8_t CORNER[4][4] = {
    {17, 18, 24, 47}, {18, 21, 26, 66}, {24, 26, 56, 99}, {47, 66, 99, 99}};
  Natural all{};
  all.fill(::FLAT);
  for (Whole y = 0; y < 4; ++y)
    for (Whole x = 0; x < 4; ++x) all[y * SIDE + x] = CORNER[y][x];
  return all;
}

constexpr auto walked() -> Natural {
  Natural steps{};
  Whole step = 0;
  for (Whole line = 0; line < 2 * SIDE - 1; ++line)
    for (Whole each = 0; each <= line; ++each) {
      const Whole down = line % 2 == 0 ? line - each : each;
      const Whole over = line - down;
      if (down < SIDE && over < SIDE)
        steps[step++] = std::uint8_t(over * SIDE + down);
    }
  return steps;
}
constexpr Natural STEPS = ::walked();

auto scaled(const Natural &base, Whole share) -> std::array<Byte, CELLS> {
  std::array<Byte, CELLS> all{};
  for (Whole step = 0; step < CELLS; ++step) {
    const Whole place = ::STEPS[step];
    const Whole natural = place % SIDE * SIDE + place / SIDE;
    const Whole value = (base[natural] * share + ::HALF) / ::HUNDRED;
    all[step] =
      std::bit_cast<Byte>(std::uint8_t(std::clamp(value, Whole{1}, ::MOST)));
  }
  return all;
}

}  // namespace

auto PHOTO::EXPORT::JPEG::turned() -> const Natural & { return ::STEPS; }

auto PHOTO::EXPORT::JPEG::tables(Whole quality) -> Tables {
  const Whole held = std::clamp(quality, Whole{1}, ::HUNDRED);
  const Whole share =
    held < ::HALF ? ::HALF * ::HUNDRED / held : 2 * (::HUNDRED - held);
  return {::scaled(::BRIGHT, share), ::scaled(::dull(), share)};
}
