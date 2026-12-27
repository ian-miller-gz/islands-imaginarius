// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <utility>

#include "export.deflate.pen.hpp"

namespace {
using namespace PHOTO::EXPORT::DEFLATE;

constexpr Whole STOP = 256;
constexpr Whole LITERALS = 286, DISTANCES = 30, MOST = 15;
constexpr Whole DYNAMIC = 2, WAY = 2;

auto parted(Whole value, Whole steps) -> Part {
  if (value < Whole{2} << steps) return {value};
  const Whole bits = Whole(std::bit_width(value)) - steps - 1;
  return {
    (bits << steps) + (value >> bits), value & ((Whole{1} << bits) - 1), bits};
}

auto length(Whole length) -> Part {
  if (length == LONGEST) return {::LITERALS - 1};
  Part part = ::parted(length - LEAST, 2);
  part.symbol += ::STOP + 1;
  return part;
}

template <typename Plain, typename Matched>
void walked(const Vector<Word> &marks, Plain plain, Matched matched) {
  constexpr Word DISTANCE = (Word{1} << LENGTH) - 1;
  for (const Word mark : marks)
    if (mark < ::STOP)
      plain(Part{mark});
    else
      matched(::length(mark >> LENGTH), ::parted((mark & DISTANCE) - 1, 1));
}

constexpr Whole WIDEST = 6, SPARE = 16;

void told(Work &work, const Code &literals, const Code &distances) {
  const Whole held = work.made.size();
  work.made.resize(held + work.marks.size() * ::WIDEST + ::SPARE);
  Pen pen{&work.made[held], work.bits, work.count};
  ::walked(
    work.marks, [&](const Part &part) { pen.lay(literals, part); },
    [&](const Part &length, const Part &distance) {
      pen.lay(literals, length);
      pen.lay(distances, distance);
    });
  pen.lift(work);
}

}  // namespace

void PHOTO::EXPORT::DEFLATE::block(Work &work, Flag last) {
  Vector<Whole> marks(::LITERALS), reaches(::DISTANCES);
  marks[::STOP] = 1;
  ::walked(
    work.marks, [&](const Part &part) { ++marks[part.symbol]; },
    [&](const Part &length, const Part &distance) {
      ++marks[length.symbol];
      ++reaches[distance.symbol];
    });
  const Code literals = coded(std::move(marks), ::MOST);
  const Code distances = coded(std::move(reaches), ::MOST);
  lay(work, last ? 1 : 0, 1);
  lay(work, ::DYNAMIC, ::WAY);
  state(work, literals, distances);
  ::told(work, literals, distances);
  lay(work, literals, {::STOP});
  work.marks.clear();
}

auto PHOTO::EXPORT::DEFLATE::ready(Work &work) -> Vector<Byte> {
  return std::exchange(work.made, {});
}
