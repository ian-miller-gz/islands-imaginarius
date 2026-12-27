// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "psd.bytes.hpp"

namespace {
using namespace PHOTO::PSD;

constexpr Whole UNIT = 2, COUNT = 4, LONGEST = 255, LETTERS = 0x80;
constexpr Whole ABOVE = 0x10000, HIGH = 0xd800, LOW = 0xdc00, PAST = 0xe000;
constexpr Whole HALF = 10, PART = 0x3ff;

auto paired(Body &body, Whole unit) -> Whole {
  if (unit < ::HIGH || unit >= ::LOW || left(body) < ::UNIT) return unit;
  Body ahead = body;
  const Whole other = whole(ahead, ::UNIT);
  if (other < ::LOW || other >= ::PAST) return unit;
  body = ahead;
  return ::ABOVE + ((unit & ::PART) << ::HALF | (other & ::PART));
}

void unit(Bytes &out, Whole code, Whole &count) {
  if (code >= ::ABOVE) {
    ::unit(out, ::HIGH | (code - ::ABOVE) >> ::HALF, count);
    code = ::LOW | (code & ::PART);
  }
  put(out, std::int64_t(code), ::UNIT);
  ++count;
}

}  // namespace

auto PHOTO::PSD::text(Body &body, Whole count) -> String {
  const Byte *at = raw(body, count);
  return at == nullptr ? String() : String(at, count);
}

auto PHOTO::PSD::wide(Body &body) -> String {
  Body units = part(body, whole(body, ::COUNT) * ::UNIT);
  String made;
  while (left(units) > 0) {
    const Whole code = ::paired(units, whole(units, ::UNIT));
    if (!UNICODE::control(code) && code != 0) made += UNICODE::encode(code);
  }
  return made;
}

void PHOTO::PSD::wide(Bytes &out, const String &text) {
  const Whole at = out.size();
  Whole count = 0;
  put(out, 0, ::COUNT);
  for (Whole index = 0; index < text.size();)
    ::unit(out, UNICODE::decode(text, index), count);
  Bytes told;
  put(told, std::int64_t(count), ::COUNT);
  std::ranges::copy(told, out.begin() + std::ptrdiff_t(at));
}

void PHOTO::PSD::counted(Bytes &out, const String &text, Whole by) {
  const Whole from = out.size();
  String plain;
  for (Whole index = 0; index < text.size() && plain.size() < ::LONGEST;) {
    const Whole code = UNICODE::decode(text, index);
    plain += code < ::LETTERS ? Byte(code) : '?';
  }
  put(out, std::int64_t(plain.size()), 1);
  put(out, plain);
  fill(out, from, by);
}
