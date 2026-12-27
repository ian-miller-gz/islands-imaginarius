// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <bit>
#include <cstring>

#include "export.deflate.internal.hpp"

namespace {
using namespace PHOTO::EXPORT::DEFLATE;

constexpr Whole NEAR =
  4096;
constexpr Word SPREAD = 0x9E3779B1, DROPPED = 17, EIGHT = 8;

auto sorted(const Byte *bytes, Whole least) -> Whole {
  Word three = std::uint8_t(bytes[0]) | Word(std::uint8_t(bytes[1])) << 8 |
               Word(std::uint8_t(bytes[2])) << 16;
  if (least > LEAST) three |= Word(std::uint8_t(bytes[3])) << 24;
  return three * ::SPREAD >> ::DROPPED;
}

auto equal(const Byte *one, const Byte *two, Whole most) -> Whole {
  Whole length = 0;
  for (; length + ::EIGHT <= most; length += ::EIGHT) {
    std::uint64_t first = 0, second = 0;
    std::memcpy(&first, one + length, ::EIGHT);
    std::memcpy(&second, two + length, ::EIGHT);
    if (first != second)
      return length + Whole(std::countr_zero(first ^ second)) / ::EIGHT;
  }
  while (length < most && one[length] == two[length]) ++length;
  return length;
}

auto left(const Work &work, Whole at) -> Whole {
  const Whole end = work.start + work.held.size();
  return at < end ? end - at : 0;
}

}  // namespace

auto PHOTO::EXPORT::DEFLATE::match(const Work &work, Whole at) -> Match {
  const Whole most = std::min(LONGEST, ::left(work, at));
  if (most < work.least) return {};
  const Byte *here = work.held.data() + (at - work.start);
  Match best{work.least - 1, 0};
  Whole place = work.newest[::sorted(here, work.least)];
  for (Whole step = 0; step < work.steps && place != 0; ++step) {
    const Whole distance = at + 1 - place;
    if (distance > WINDOW) break;
    const Byte *there = here - distance;
    if (there[best.length] == here[best.length])
      if (const Whole length = ::equal(there, here, most); length > best.length)
        best = {length, distance};
    if (best.length == most) break;
    const Whole before = work.earlier[(place - 1) % WINDOW];
    place = before < place ? before : 0;
  }
  const Flag dear = best.length == LEAST && best.distance > ::NEAR;
  return best.distance == 0 || dear ? Match{} : best;
}

void PHOTO::EXPORT::DEFLATE::enter(Work &work, Whole at) {
  if (::left(work, at) < work.least) return;
  Word &newest = work.newest[::sorted(&work.held[at - work.start], work.least)];
  work.earlier[at % WINDOW] = newest;
  newest = Word(at + 1);
}
