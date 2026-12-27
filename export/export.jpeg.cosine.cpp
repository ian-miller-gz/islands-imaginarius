// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "export.jpeg.internal.hpp"

namespace {
using namespace PHOTO::EXPORT::JPEG;
using Block = Float[SIDE][SIDE];

constexpr Whole HALF = SIDE / 2;
constexpr Float SHIFTED = 32768.0f;

struct Waves {
  Float rows[SIDE][HALF];
};

auto waved() -> Waves {
  Waves waves{};
  for (Whole each = 0; each < SIDE; ++each)
    for (Whole x = 0; x < ::HALF; ++x)
      waves.rows[each][x] = Float(
        (each == 0 ? std::numbers::sqrt2 / 4 : 0.5) *
        std::cos(double((2 * x + 1) * each) * std::numbers::pi / 16));
  return waves;
}

void passed(const Block &from, Block &to) {
  static const Waves WAVES = ::waved();
  Float folded[2][::HALF][SIDE];
  for (Whole x = 0; x < ::HALF; ++x)
    for (Whole each = 0; each < SIDE; ++each) {
      folded[0][x][each] = from[x][each] + from[SIDE - 1 - x][each];
      folded[1][x][each] = from[x][each] - from[SIDE - 1 - x][each];
    }
  for (Whole wave = 0; wave < SIDE; ++wave) {
    const auto &half = folded[wave % 2];
    const Float *by = WAVES.rows[wave];
    for (Whole each = 0; each < SIDE; ++each)
      to[wave][each] = half[0][each] * by[0] + half[1][each] * by[1] +
                       half[2][each] * by[2] + half[3][each] * by[3];
  }
}

}  // namespace

void PHOTO::EXPORT::JPEG::cosine(
  const Float *from, Whole wide, const std::array<Float, CELLS> &shares,
  Cells &to) {
  ::Block block, turned;
  for (Whole y = 0; y < SIDE; ++y)
    for (Whole x = 0; x < SIDE; ++x) block[y][x] = from[y * wide + x];
  ::passed(block, turned);
  for (Whole y = 0; y < SIDE; ++y)
    for (Whole x = 0; x < SIDE; ++x) block[x][y] = turned[y][x];
  ::passed(block, turned);
  const Float *cells = &turned[0][0];
  for (Whole each = 0; each < CELLS; ++each)
    to[each] = std::int32_t(cells[each] * shares[each] + ::SHIFTED + 0.5f) -
               std::int32_t(::SHIFTED);
}
