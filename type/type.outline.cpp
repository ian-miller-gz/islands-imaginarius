// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "type.font.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr double THIRD = 2.0 / 3.0;

struct Seat {
  Point at;
  double scale = 0;
  auto operator()(double x, double y) const -> Point {
    return {at.x + x * scale, at.y - y * scale};
  }
};

auto toward(Point from, Point to) -> Point {
  return {
    from.x + (to.x - from.x) * ::THIRD, from.y + (to.y - from.y) * ::THIRD};
}

void go(const stbtt_vertex &next, const Seat &seat, Line &line) {
  Knot knot = corner(seat(next.x, next.y));
  Point &out = line.knots.back().out;
  const Point one = seat(next.cx, next.cy);
  if (next.type == STBTT_vcurve) {
    out = ::toward(line.knots.back().at, one);
    knot.in = ::toward(knot.at, one);
  }
  if (next.type == STBTT_vcubic) {
    out = one;
    knot.in = seat(next.cx1, next.cy1);
  }
  line.knots.push_back(knot);
}

}  // namespace

void PHOTO::FONTS::draw(
  const Font &font, Integer glyph, PATH::Point at, double size,
  PATH::Path &path) {
  stbtt_vertex *shape = nullptr;
  const int count = stbtt_GetGlyphShape(&font.info, int(glyph), &shape);
  const ::Seat seat{at, size * font.scale};
  for (int one = 0; one < count; ++one) {
    if (shape[one].type != STBTT_vmove) {
      if (!path.lines.empty()) ::go(shape[one], seat, path.lines.back());
      continue;
    }
    join(path);
    path.lines.push_back({{corner(seat(shape[one].x, shape[one].y))}, true});
  }
  join(path);
  stbtt_FreeShape(&font.info, shape);
}
