// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "export.deflate.internal.hpp"

namespace {
using namespace PHOTO::EXPORT::DEFLATE;

constexpr Whole PRIME = 65521, EIGHT = 8, NONE = 3, SIGNED = 16;
constexpr Whole STORED = 0xFFFF0000;

}  // namespace

auto PHOTO::EXPORT::DEFLATE::piece(
  const Vector<Byte> &raw, Flag last, Whole steps, Whole least) -> Piece {
  Work work = begin();
  work.made.clear();
  work.steps = steps;
  work.least = least;
  feed(work, raw);
  finish(work, last);
  if (!last) lay(work, 0, ::NONE);
  if (work.count > 0) lay(work, 0, ::EIGHT - work.count);
  if (!last) lay(work, ::STORED, 2 * ::SIGNED);
  return {ready(work), work.low, work.high, raw.size()};
}

auto PHOTO::EXPORT::DEFLATE::joined(const Piece &one, const Piece &two)
  -> Piece {
  const Whole before = (one.low + ::PRIME - 1) % ::PRIME;
  return {
    {},
    (before + two.low) % ::PRIME,
    (one.high + two.high + two.count % ::PRIME * before) % ::PRIME,
    one.count + two.count};
}
