// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <charconv>

#include "path.text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

void put(String &text, double value) {
  std::array<char, 32> digits{};
  const auto made =
    std::to_chars(digits.data(), digits.data() + digits.size(), value);
  if (text.back() < 'A') text += ' ';
  text.append(digits.data(), made.ptr);
}

void put(String &text, char letter, std::initializer_list<Point> points) {
  if (!text.empty()) text += ' ';
  text += letter;
  for (const Point &point : points) {
    ::put(text, point.x);
    ::put(text, point.y);
  }
}

auto straight(const Knot &from, const Knot &to) -> Flag {
  return from.out == from.at && to.in == to.at;
}

void piece(String &text, const Knot &from, const Knot &to) {
  if (::straight(from, to)) return ::put(text, 'L', {to.at});
  ::put(text, 'C', {from.out, to.in, to.at});
}

void line(String &text, const Line &line) {
  const Knot &first = line.knots.front(), &last = line.knots.back();
  ::put(text, 'M', {first.at});
  if (!line.closed && first.in != first.at) ::put(text, 'I', {first.in});
  for (Whole place = 1; place < line.knots.size(); ++place)
    ::piece(text, line.knots[place - 1], line.knots[place]);
  if (!line.closed) {
    if (last.out != last.at) ::put(text, 'O', {last.out});
    return;
  }
  if (!::straight(last, first) || last.at == first.at)
    ::piece(text, last, first);
  ::put(text, 'Z', {});
}

}  // namespace

auto PHOTO::PATH::written(const Path &path) -> String {
  String text;
  for (const Line &line : path.lines)
    if (!line.knots.empty()) ::line(text, line);
  return text;
}
