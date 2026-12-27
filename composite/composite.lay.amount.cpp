// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.lay.hpp"

namespace {
using namespace PHOTO;
using COMPOSITE::BATCH;
using PICTURE::Strip;

constexpr Float FULL = PALETTE::WHOLE, LEAST = 1e-6f, PARTS = 16777216.0f;
constexpr Word SIDE = PICTURE::SIDE;

[[gnu::always_inline]] constexpr auto noise(Word x, Word y) -> Float {
  Word mixed = x * 0x9e3779b1u ^ y * 0x85ebca77u;
  mixed = (mixed ^ mixed >> 15) * 0x2c1b3c6du;
  mixed = (mixed ^ mixed >> 12) * 0x297a2d39u;
  return Float(int((mixed ^ mixed >> 15) >> 8)) / ::PARTS;
}

auto whole(const Float *from) -> Flag {
  Word apart = 0;
  for (Whole at = 0; at < BATCH; ++at)
    apart |=
      __builtin_bit_cast(Word, from[at]) ^ __builtin_bit_cast(Word, 1.0f);
  return apart == 0;
}

}  // namespace

auto PHOTO::COMPOSITE::amount(
  const PICTURE::Channel *mask, Float density, Float weight) -> Amount {
  Amount made;
  Float *to = made.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) to[at] = weight;
  if (mask == nullptr) return made;
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at)
    to[at] = weight * (1.0f - density * (1.0f - Float(mask[at]) / ::FULL));
  return made;
}

auto PHOTO::COMPOSITE::none(const Amount &amount) -> Flag {
  const Float *from = amount.data();
  Word all = 0;
  for (Whole at = 0; at < BATCH; ++at)
    all |= __builtin_bit_cast(Word, from[at]);
  return all == 0;
}

void PHOTO::COMPOSITE::grain(Amount &amount, PICTURE::Cell from) {
  Float *to = amount.data();
  const Word east = Word(from.x), south = Word(from.y);
#pragma GCC ivdep
  for (Word at = 0; at < Word(BATCH); ++at)
    to[at] =
      to[at] > ::noise(east + at % ::SIDE, south + at / ::SIDE) ? 1.0f : 0.0f;
}

void PHOTO::COMPOSITE::straighten(Strip &strip) {
  const Float *alpha = strip.alpha.data();
  if (::whole(alpha)) return;
  for (Amount *plane : {&strip.red, &strip.green, &strip.blue}) {
    Float *to = plane->data();
#pragma GCC ivdep
    for (Whole at = 0; at < BATCH; ++at) {
      const Float laid = to[at] / (alpha[at] > ::LEAST ? alpha[at] : 1.0f);
      to[at] = alpha[at] > ::LEAST ? laid : 0.0f;
    }
  }
}

void PHOTO::COMPOSITE::blend(
  Strip &under, const Strip &upper, const Amount &by) {
  const auto plane = [&](Amount &below, const Amount &above) {
    Float *to = below.data();
    const Float *from = above.data(), *part = by.data();
#pragma GCC ivdep
    for (Whole at = 0; at < BATCH; ++at)
      to[at] = from[at] * part[at] + to[at] * (1.0f - part[at]);
  };
  plane(under.red, upper.red);
  plane(under.green, upper.green);
  plane(under.blue, upper.blue);
  plane(under.alpha, upper.alpha);
}
