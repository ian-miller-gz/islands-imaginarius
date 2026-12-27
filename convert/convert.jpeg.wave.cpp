// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cstring>

#include "convert.jpeg.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr Whole WIDE = SIDE / 2;

using Lane [[gnu::vector_size(WIDE * sizeof(Float))]] = Float;
using Tally [[gnu::vector_size(WIDE * sizeof(std::int32_t))]] = std::int32_t;
using Side =
  std::array<Lane, SIDE>;
using Block = std::array<Side, 2>;

constexpr std::array<Float, SIDE> HALF = {0.5f,        0.49039264f, 0.46193977f,
                                          0.41573481f, 0.35355339f, 0.27778512f,
                                          0.19134172f, 0.09754516f};

void summed(Side &rows) {
  const auto &[none, a, b, c, d, e, f, g] = ::HALF;
  const auto [w0, w1, w2, w3, w4, w5, w6, w7] = rows;
  const Lane flat = (w0 + w4) * d, bent = (w0 - w4) * d;
  const Lane wide = w2 * b + w6 * f, thin = w2 * f - w6 * b;
  const Lane even[] = {flat + wide, bent + thin, bent - thin, flat - wide};
  const Lane odd[] = {
    w1 * a + w3 * c + w5 * e + w7 * g, w1 * c - w3 * g - w5 * a - w7 * e,
    w1 * e - w3 * a + w5 * g + w7 * c, w1 * g - w3 * e + w5 * c - w7 * a};
  for (Whole x = 0; x < WIDE; ++x) {
    rows[x] = even[x] + odd[x];
    rows[SIDE - 1 - x] = even[x] - odd[x];
  }
}

void laid(const Lane *from, Lane *to) {
  const Lane a = __builtin_shufflevector(from[0], from[1], 0, 4, 1, 5);
  const Lane b = __builtin_shufflevector(from[0], from[1], 2, 6, 3, 7);
  const Lane c = __builtin_shufflevector(from[2], from[3], 0, 4, 1, 5);
  const Lane d = __builtin_shufflevector(from[2], from[3], 2, 6, 3, 7);
  to[0] = __builtin_shufflevector(a, c, 0, 1, 4, 5);
  to[1] = __builtin_shufflevector(a, c, 2, 3, 6, 7);
  to[2] = __builtin_shufflevector(b, d, 0, 1, 4, 5);
  to[3] = __builtin_shufflevector(b, d, 2, 3, 6, 7);
}

auto turned(const Block &from) -> Block {
  Block to;
  for (Whole half = 0; half < 2; ++half)
    for (Whole part = 0; part < 2; ++part)
      ::laid(&from[half][part * WIDE], &to[part][half * WIDE]);
  return to;
}

auto taken(const std::int16_t *cells, const Float *shares) -> Lane {
  const Tally four{cells[0], cells[1], cells[2], cells[3]};
  Lane by;
  std::memcpy(&by, shares, sizeof(by));
  return __builtin_convertvector(four, Lane) * by;
}

void given(const Lane &row, std::uint8_t *to) {
  const Lane low{}, high = low + 255.0f, value = row + 128.5f;
  const Lane held = value > low ? (value < high ? value : high) : low;
  const Tally four = __builtin_convertvector(held, Tally);
  std::array<std::uint64_t, 2> pairs;
  std::memcpy(pairs.data(), &four, sizeof(four));
  for (std::uint64_t &pair : pairs) pair = (pair | pair >> 24) & 0xFFFF;
  const auto made = std::uint32_t(pairs[0] | pairs[1] << 16);
  std::memcpy(to, &made, sizeof(made));
}

}  // namespace

void PHOTO::CONVERT::JPEG::waved(
  const std::int16_t *cells, const std::array<Float, CELLS> &shares,
  std::uint8_t *to, Whole wide) {
  Block rows;
  for (Whole y = 0; y < SIDE; ++y) {
    rows[0][y] = ::taken(cells + y * SIDE, &shares[y * SIDE]);
    rows[1][y] = ::taken(cells + y * SIDE + WIDE, &shares[y * SIDE + WIDE]);
  }
  for (Whole pass = 0; pass < 2; ++pass) {
    for (Side &side : rows) ::summed(side);
    rows = ::turned(rows);
  }
  for (Whole y = 0; y < SIDE; ++y, to += wide) {
    ::given(rows[0][y], to);
    ::given(rows[1][y], to + WIDE);
  }
}
