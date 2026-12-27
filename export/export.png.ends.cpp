// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "export.png.internal.hpp"

namespace {
using namespace PHOTO::EXPORT;

constexpr Float METRE = 39.3700787f;

}  // namespace

auto PHOTO::EXPORT::PNG::head(const EXPORT::Look &look, Kind kind)
  -> Vector<Byte> {
  Vector<Byte> file, dots;
  headed(file, look.size, kind);
  const Whole metre = Whole(std::max(look.dots, 1.0f) * ::METRE + 0.5f);
  for (Whole side = 0; side < 2; ++side) number(dots, metre);
  dots.push_back(1);
  chunk(file, "pHYs", dots);
  if (kind == INDEXED) coloured(file, look.colours);
  return file;
}

auto PHOTO::EXPORT::PNG::tail(const Vector<DEFLATE::Piece> &pieces)
  -> Vector<Byte> {
  DEFLATE::Piece all;
  for (const DEFLATE::Piece &each : pieces) all = joined(all, each);
  Vector<Byte> file, sum;
  number(sum, all.high << 16 | all.low);
  chunk(file, "IDAT", sum);
  chunk(file, "IEND", {});
  return file;
}
