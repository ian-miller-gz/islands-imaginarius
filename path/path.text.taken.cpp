// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <cmath>
#include <string_view>

#include "path.text.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr std::string_view BLANKS = " \t\r\n,";

auto number(Reading &reading, double &to) -> Flag {
  skip(reading);
  if (reading.at != reading.end && *reading.at == '+') ++reading.at;
  const auto [at, refusal] = std::from_chars(reading.at, reading.end, to);
  reading.at = at;
  return refusal == std::errc{} && std::isfinite(to);
}

auto point(Reading &reading, Point &to) -> Flag {
  return ::number(reading, to.x) && ::number(reading, to.y);
}

void add(Reading &reading, Point at, Point in) {
  reading.path.lines.back().knots.push_back({at, in, at});
  ++reading.knots;
}

auto curve(Reading &reading) -> Flag {
  Point out, in, at;
  if (!::point(reading, out) || !::point(reading, in) || !::point(reading, at))
    return false;
  reading.path.lines.back().knots.back().out = out;
  ::add(reading, at, in);
  return true;
}

auto shut(Reading &reading) -> Flag {
  Vector<Knot> &knots = reading.path.lines.back().knots;
  reading.path.lines.back().closed = true;
  reading.open = false;
  if (knots.size() < 2 || knots.back().at != knots.front().at) return true;
  knots.front().in = knots.back().in;
  knots.pop_back();
  return true;
}

}  // namespace

void PHOTO::PATH::skip(Reading &reading) {
  while (reading.at != reading.end && ::BLANKS.contains(*reading.at))
    ++reading.at;
}

auto PHOTO::PATH::taken(Reading &reading, char letter) -> Flag {
  if (letter == 'Z') return ::shut(reading);
  if (letter == 'C') return ::curve(reading);
  Point at;
  if (!::point(reading, at)) return false;
  Vector<Line> &lines = reading.path.lines;
  if (letter == 'M') lines.push_back({{}, false});
  if (letter == 'I') lines.back().knots.back().in = at;
  if (letter == 'O') lines.back().knots.back().out = at;
  if (letter == 'M' || letter == 'L') ::add(reading, at, at);
  if (letter == 'M') reading.open = true;
  return true;
}
