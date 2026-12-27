// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <string_view>

#include "convert.head.internal.hpp"

namespace {
using namespace PHOTO::CONVERT::HEAD;
using namespace std::string_view_literals;

constexpr Whole TWO = 2, FOUR = 4;
constexpr Float LEAST = 1.0f, MOST = 9600.0f, PLAIN = 72.0f, NEAR = 0.02f;
constexpr Float INCH = 0.0254f, CENTIMETRES = 2.54f;

constexpr std::string_view JFIF = "JFIF\0"sv;
constexpr Whole UNIT = 7, ACROSS = 8, INCHES = 1, METRIC = 2;

constexpr Whole FIRST = 8, BODY = 8, SUM = 4, METRE = 8;

}  // namespace

auto PHOTO::CONVERT::HEAD::jfif(const Reader &part) -> Float {
  if (!part.bytes.starts_with(::JFIF)) return 0.0f;
  const Float told = Float(part.number(::ACROSS, ::TWO).value_or(0));
  const auto unit = part.number(::UNIT, 1);
  if (unit == ::INCHES) return told;
  return unit == ::METRIC ? told * ::CENTIMETRES : 0.0f;
}

auto PHOTO::CONVERT::HEAD::physical(const Reader &file) -> Float {
  const Reader all{file.bytes, true};
  for (Whole at = ::FIRST; at < all.bytes.size();) {
    const auto length = all.number(at, ::FOUR);
    const Reader name = all.from(at + ::FOUR, ::FOUR);
    if (!length || name.bytes == "IDAT") return 0.0f;
    const Reader body = all.from(at + ::BODY, *length);
    if (name.bytes == "pHYs")
      return body.number(::METRE, 1) == 1 ? inches(*body.number(0, ::FOUR))
                                          : 0.0f;
    at += ::BODY + *length + ::SUM;
  }
  return 0.0f;
}

auto PHOTO::CONVERT::HEAD::inches(Whole metre) -> Float {
  return Float(metre) * ::INCH;
}

auto PHOTO::CONVERT::HEAD::dots(Float told) -> Float {
  if (!(told >= ::LEAST && told <= ::MOST)) return ::PLAIN;
  const Float whole = std::round(told);
  return std::abs(told - whole) < ::NEAR ? whole : told;
}
