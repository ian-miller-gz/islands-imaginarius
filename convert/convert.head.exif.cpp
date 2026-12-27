// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.head.internal.hpp"

namespace {
using namespace PHOTO::CONVERT::HEAD;
using namespace std::string_view_literals;

constexpr std::string_view EXIF = "Exif\0\0"sv;
constexpr Whole TWO = 2, FOUR = 4, ENTRY = 12, VALUE = 8, TURNS = 8;
constexpr Whole TURNED = 0x0112, ACROSS = 0x011A, UNIT = 0x0128;
constexpr Whole METRIC = 3;
constexpr Float CENTIMETRES = 2.54f;

auto fraction(const Reader &facts, Whole at) -> Float {
  const Whole over = facts.number(at, ::FOUR).value_or(0);
  const Whole under = facts.number(at + ::FOUR, ::FOUR).value_or(0);
  return under == 0 ? 0.0f : Float(over) / Float(under);
}

}  // namespace

auto PHOTO::CONVERT::HEAD::exif(const Reader &part) -> Exif {
  if (!part.bytes.starts_with(::EXIF)) return {};
  Reader facts = part.from(::EXIF.size());
  facts.large = facts.bytes.starts_with("MM");
  const Reader list = facts.from(facts.number(::FOUR, ::FOUR).value_or(0));
  const Whole count = list.number(0, ::TWO).value_or(0);
  Exif told;
  Flag metric = false;
  for (Whole each = 0; each < count; ++each) {
    const Reader entry = list.from(::TWO + each * ::ENTRY);
    if (entry.bytes.empty()) break;
    const Whole name = entry.number(0, ::TWO).value_or(0);
    const Whole value = entry.number(::VALUE, ::TWO).value_or(0);
    if (name == ::TURNED && value >= 1 && value <= ::TURNS) told.turn = value;
    if (name == ::UNIT) metric = value == ::METRIC;
    if (name == ::ACROSS)
      told.dots = ::fraction(facts, entry.number(::VALUE, ::FOUR).value_or(0));
  }
  if (metric) told.dots *= ::CENTIMETRES;
  return told;
}
