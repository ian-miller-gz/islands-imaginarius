// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "path.near.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

auto between(Point one, Point other, double share) -> Point {
  return {
    one.x + (other.x - one.x) * share, one.y + (other.y - one.y) * share};
}

struct Halves {
  Point a, c, d, e, m;
};

auto halves(const Knot &from, const Knot &to, double share) -> Halves {
  const Point a = ::between(from.at, from.out, share);
  const Point b = ::between(from.out, to.in, share);
  const Point c = ::between(to.in, to.at, share);
  const Point d = ::between(a, b, share), e = ::between(b, c, share);
  return {a, c, d, e, ::between(d, e, share)};
}

auto straight(const Knot &from, const Knot &to) -> Flag {
  return from.out == from.at && to.in == to.at;
}

}  // namespace

auto PHOTO::PATH::along(const Path &path, Seat from, double share) -> Point {
  const Vector<Knot> &knots = path.lines[from.line].knots;
  const Knot &one = knots[from.knot];
  const Knot &other = knots[(from.knot + 1) % knots.size()];
  if (::straight(one, other)) return ::between(one.at, other.at, share);
  return ::halves(one, other, share).m;
}

auto PHOTO::PATH::split(Path path, Seat from, double share) -> Path {
  Vector<Knot> &knots = path.lines[from.line].knots;
  Knot &one = knots[from.knot], &other = knots[(from.knot + 1) % knots.size()];
  Knot made = corner(::between(one.at, other.at, share));
  if (!::straight(one, other)) {
    const auto [a, c, d, e, m] = ::halves(one, other, share);
    one.out = a;
    other.in = c;
    made = {m, d, e, true};
  }
  knots.insert(knots.begin() + std::ptrdiff_t(from.knot) + 1, made);
  return path;
}

auto PHOTO::PATH::parted(Path path, Seat seat) -> Path {
  Line &line = path.lines[seat.line];
  line.knots.erase(line.knots.begin() + std::ptrdiff_t(seat.knot));
  if (line.knots.size() < 2) line.closed = false;
  if (line.knots.empty())
    path.lines.erase(path.lines.begin() + std::ptrdiff_t(seat.line));
  return path;
}

auto PHOTO::PATH::reversed(Line line) -> Line {
  std::ranges::reverse(line.knots);
  for (Knot &knot : line.knots) std::swap(knot.in, knot.out);
  return line;
}
