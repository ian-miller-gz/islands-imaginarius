// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;

auto row(const Laid &laid, double y) -> Whole {
  const double middle = (laid.fall - laid.rise) / 2;
  Whole best = 0;
  for (Whole one = 1; one < laid.rows.size(); ++one)
    if (
      std::abs(laid.rows[one].y + middle - y) <
      std::abs(laid.rows[best].y + middle - y))
      best = one;
  return best;
}

auto within(const Laid &laid, Whole place, Whole byte) -> Flag {
  const Row &row = laid.rows[place];
  if (byte < row.from || byte > row.to) return false;
  if (byte < row.to || place + 1 == laid.rows.size()) return true;
  return laid.rows[place + 1].from != row.to;
}

}  // namespace

auto PHOTO::FONTS::nearest(
  const Laid &laid, const String &words, PATH::Point at) -> Whole {
  const Whole place = ::row(laid, at.y);
  Whole best = laid.rows[place].from, byte = 0;
  double least = HUGE_VAL;
  for (const PATH::Point &stop : laid.stops) {
    const double far = std::abs(stop.x - at.x);
    if (::within(laid, place, byte) && far < least) {
      best = byte;
      least = far;
    }
    if (byte < words.size()) UNICODE::decode(words, byte);
  }
  return best;
}

auto PHOTO::FONTS::stop(const Laid &laid, const String &words, Whole byte)
  -> PATH::Point {
  Whole at = 0;
  for (const PATH::Point &stop : laid.stops) {
    if (at >= byte || at >= words.size()) return stop;
    UNICODE::decode(words, at);
  }
  return laid.stops.empty() ? PATH::Point{} : laid.stops.back();
}
