// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;

constexpr double ROUNDING = 1e-6;

auto square(Whole code) -> Flag {
  return (code >= 0x2E80 && code < 0xD7B0) ||
         (code >= 0xF900 && code < 0xFB00) ||
         (code >= 0xFF00 && code < 0xFFF0) ||
         (code >= 0x20000 && code < 0x40000);
}

auto parted(const Letter &one, const Letter &next) -> Flag {
  if (space(next.code)) return false;
  return space(one.code) || one.code == '-' || one.code == 0x2010 ||
         one.code == 0x2013 || one.code == 0x2014 || ::square(one.code) ||
         ::square(next.code);
}

auto end(
  const Vector<Letter> &letters, Whole from, double wide, double tracking)
  -> Whole {
  double pen = 0;
  Whole seam = from;
  for (Whole at = from; at < letters.size(); ++at) {
    const Letter &letter = letters[at];
    if (letter.code == '\n') return at;
    if (at > from && ::parted(letters[at - 1], letter)) seam = at;
    pen += (at > from ? letter.kern : 0) + letter.wide;
    const Flag past = wide > 0 && pen > wide + ::ROUNDING;
    if (past && at > from && !space(letter.code))
      return seam > from ? seam : at;
    pen += tracking;
  }
  return letters.size();
}

}  // namespace

auto PHOTO::FONTS::wrapped(
  const Vector<Letter> &letters, double wide, double tracking) -> Vector<Span> {
  Vector<Span> rows;
  for (Whole from = 0;;) {
    const Whole to = ::end(letters, from, wide, tracking);
    rows.push_back({from, to});
    if (to == letters.size()) return rows;
    from = letters[to].code == '\n' ? to + 1 : to;
  }
}

auto PHOTO::FONTS::breadth(
  const Vector<Letter> &letters, Span row, double tracking) -> double {
  double pen = 0, wide = 0;
  for (Whole at = row.from; at < row.to; ++at) {
    pen += (at > row.from ? letters[at].kern : 0) + letters[at].wide;
    if (!space(letters[at].code)) wide = pen;
    pen += tracking;
  }
  return wide;
}
