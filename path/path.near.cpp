// SPDX-License-Identifier: AGPL-3.0-or-later
#include "path.near.hpp"

#include <algorithm>
#include <utility>

#include "path.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr Whole SAMPLES = 24, HALVINGS = 24;

struct Best {
  Near near;
  double least = 0;
  void meet(Point at, Point place, const Near &one) {
    const double away = far(at, place);
    if (away > least || (away == least && near.part != NOTHING)) return;
    near = one;
    least = away;
  }
};

void handled(
  Best &best, const Path &path, Point at, const Vector<Seat> &open) {
  for (const Seat &seat : open) {
    if (seat.line >= path.lines.size()) continue;
    const Line &line = path.lines[seat.line];
    if (seat.knot >= line.knots.size()) continue;
    const Knot &knot = line.knots[seat.knot];
    if (knot.in != knot.at) best.meet(at, knot.in, {IN, seat});
    if (knot.out != knot.at) best.meet(at, knot.out, {OUT, seat});
  }
}

void knotted(Best &best, const Path &path, Point at) {
  for (Whole line = 0; line < path.lines.size(); ++line)
    for (Whole knot = 0; knot < path.lines[line].knots.size(); ++knot)
      best.meet(at, path.lines[line].knots[knot].at, {AT, {line, knot}});
}

void sampled(Best &best, const Path &path, Point at, Seat seat) {
  double share = 0, least = far(at, along(path, seat, 0));
  const auto tried = [&](double one) {
    if (one < 0 || one > 1) return;
    const double away = far(at, along(path, seat, one));
    if (away < least) least = away, share = one;
  };
  for (Whole one = 1; one <= ::SAMPLES; ++one)
    tried(double(one) / double(::SAMPLES));
  double step = 1 / double(::SAMPLES);
  for (Whole one = 0; one < ::HALVINGS; ++one, step /= 2) {
    const double about = share;
    tried(about - step);
    tried(about + step);
  }
  best.meet(at, along(path, seat, share), {ALONG, seat, share});
}

}  // namespace

auto PHOTO::PATH::pieces(const Line &line) -> Whole {
  const Whole count = line.knots.size();
  return count < 2 ? 0 : line.closed ? count : count - 1;
}

auto PHOTO::PATH::near(
  const Path &path, Point at, double within, const Vector<Seat> &open) -> Near {
  Best best{.least = within};
  ::handled(best, path, at, open);
  if (best.near.part != NOTHING) return best.near;
  ::knotted(best, path, at);
  if (best.near.part != NOTHING) return best.near;
  for (Whole line = 0; line < path.lines.size(); ++line)
    for (Whole knot = 0; knot < pieces(path.lines[line]); ++knot)
      ::sampled(best, path, at, {line, knot});
  return best.near;
}

auto PHOTO::PATH::extent(const Path &path) -> Extent {
  Extent all;
  Flag any = false;
  for (const Loop &loop : flat(path))
    for (const Point &point : loop.points) {
      if (!std::exchange(any, true)) all = {point, point};
      all.from = {std::min(all.from.x, point.x), std::min(all.from.y, point.y)};
      all.to = {std::max(all.to.x, point.x), std::max(all.to.y, point.y)};
    }
  return all;
}
