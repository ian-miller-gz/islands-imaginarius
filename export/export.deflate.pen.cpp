// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "export.deflate.pen.hpp"

void PHOTO::EXPORT::DEFLATE::lay(Work &work, Whole value, Whole count) {
  const Whole held = work.made.size();
  work.made.resize(held + sizeof(Whole));
  Pen pen{&work.made[held], work.bits, work.count};
  pen.lay(value, count);
  pen.lift(work);
}

void PHOTO::EXPORT::DEFLATE::lay(
  Work &work, const Code &code, const Part &part) {
  const Whole length = code.lengths[part.symbol];
  lay(work, code.codes[part.symbol] | part.value << length, length + part.bits);
}
