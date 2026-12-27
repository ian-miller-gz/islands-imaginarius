// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cctype>
#include <sstream>

#include "icons.internal.hpp"

namespace {
using namespace PHOTO::ICONS;

constexpr Float TENTHS = 10;

struct Hand {
  std::istringstream text;
  Vector<Path> paths;
  Flag open = false;
};

auto taken(Hand &hand, Vector<Float> &numbers) -> Flag {
  for (Float &number : numbers)
    if (!(hand.text >> number)) return false;
  return true;
}

auto line(Hand &hand) -> Line & { return hand.paths.back().lines.back(); }

void begun(Hand &hand, Kind kind) {
  Path path{.kind = kind};
  if (std::isdigit(hand.text.peek()) != 0)
    path.tone = Float(hand.text.get() - '0') / ::TENTHS;
  hand.paths.push_back(path);
  hand.open = false;
}

void lined(Hand &hand) {
  if (hand.paths.empty()) hand.paths.push_back({});
  hand.paths.back().lines.push_back({});
  hand.open = true;
}

auto spotted(Hand &hand, Char sign) -> Flag {
  Vector<Float> at(sign == 'C' ? 6 : 2);
  if (!::taken(hand, at)) return false;
  if (sign == 'M') ::lined(hand);
  if (!hand.open) return false;
  if (sign == 'C')
    bend(::line(hand), {at[0], at[1]}, {at[2], at[3]}, {at[4], at[5]});
  else
    ::line(hand).push_back({at[0], at[1]});
  return true;
}

auto turned(Hand &hand, Char sign) -> Flag {
  Vector<Float> at(sign == 'O' ? 4 : 6);
  if (!::taken(hand, at)) return false;
  if (sign == 'O' || !hand.open) ::lined(hand);
  if (sign == 'O') at.insert(at.end(), {0, 360});
  turn(::line(hand), {at[0], at[1]}, {at[2], at[3]}, at[4], at[5]);
  hand.open = sign == 'A';
  return true;
}

auto closed(Hand &hand) -> Flag {
  if (!hand.open) return false;
  ::line(hand).push_back(::line(hand).front());
  hand.open = false;
  return true;
}

auto met(Hand &hand, Char sign) -> Flag {
  switch (sign) {
    case 'S':
      return ::begun(hand, STROKE), true;
    case 'F':
      return ::begun(hand, FILL), true;
    case 'K':
      return ::begun(hand, CUT), true;
    case 'O':
    case 'A':
      return ::turned(hand, sign);
    case 'M':
    case 'L':
    case 'C':
      return ::spotted(hand, sign);
    case 'Z':
      return ::closed(hand);
    default:
      return false;
  }
}

}  // namespace

auto PHOTO::ICONS::read(const String &paths) -> Vector<Path> {
  ::Hand hand{.text = std::istringstream(paths)};
  for (Char sign = 0; hand.text >> sign;)
    if (!::met(hand, sign)) return {};
  return hand.paths;
}
