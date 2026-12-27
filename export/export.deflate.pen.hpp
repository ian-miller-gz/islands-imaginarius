// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstring>

#include "export.deflate.internal.hpp"

namespace PHOTO::EXPORT::DEFLATE {

struct Pen {
  static constexpr Whole EIGHT = 8;
  Byte *at = nullptr;
  Whole bits = 0, count = 0;

  void lay(Whole value, Whole more) {
    bits |= value << count;
    count += more;
    std::memcpy(at, &bits, sizeof(bits));
    at += count / EIGHT;
    bits >>= count / EIGHT * EIGHT;
    count %= EIGHT;
  }

  void lay(const Code &code, const Part &part) {
    const Whole length = code.lengths[part.symbol];
    lay(code.codes[part.symbol] | part.value << length, length + part.bits);
  }

  void lift(Work &work) const {
    work.made.resize(Whole(at - work.made.data()));
    work.bits = bits;
    work.count = count;
  }
};

}  // namespace PHOTO::EXPORT::DEFLATE
