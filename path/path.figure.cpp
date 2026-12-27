// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "path.figure.hpp"
#include "path.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr double HANDLE = 0.5522847498;

auto closed(const Vector<Knot> &knots) -> Path {
  Line line;
  for (const Knot &knot : knots)
    if (!line.knots.empty() && line.knots.back().at == knot.at)
      line.knots.back().out = knot.out;
    else
      line.knots.push_back(knot);
  if (line.knots.size() > 1 && line.knots.front().at == line.knots.back().at) {
    line.knots.front().in = line.knots.back().in;
    line.knots.pop_back();
  }
  for (Knot &knot : line.knots) knot.smooth = aligned(knot);
  return {{std::move(line)}};
}

auto plain(const Vector<Point> &points) -> Path {
  Line line;
  for (const Point &point : points) line.knots.push_back(corner(point));
  return {{std::move(line)}};
}

auto spread(const Vector<Point> &points, double w, double h) -> Turn {
  const auto [west, east] = std::ranges::minmax(points, {}, &Point::x);
  const auto [north, south] = std::ranges::minmax(points, {}, &Point::y);
  const double x = w / (east.x - west.x), y = h / (south.y - north.y);
  return {x, 0, 0, y, -west.x * x, -north.y * y};
}

}  // namespace

auto PHOTO::PATH::rectangle(double w, double h, double radius) -> Path {
  if (!(w > 0 && h > 0)) return {};
  const double r = std::min({radius, w / 2, h / 2});
  if (!(r > 0)) return ::plain({{0, 0}, {w, 0}, {w, h}, {0, h}});
  const double k = r - r * ::HANDLE;
  return ::closed(
    {{{r, 0}, {k, 0}, {r, 0}},
     {{w - r, 0}, {w - r, 0}, {w - k, 0}},
     {{w, r}, {w, k}, {w, r}},
     {{w, h - r}, {w, h - r}, {w, h - k}},
     {{w - r, h}, {w - k, h}, {w - r, h}},
     {{r, h}, {r, h}, {k, h}},
     {{0, h - r}, {0, h - k}, {0, h - r}},
     {{0, r}, {0, r}, {0, k}}});
}

auto PHOTO::PATH::ellipse(double w, double h) -> Path {
  if (!(w > 0 && h > 0)) return {};
  const double x = w / 2, y = h / 2;
  const double a = x * ::HANDLE, b = y * ::HANDLE;
  return ::closed(
    {{{x, 0}, {x - a, 0}, {x + a, 0}},
     {{w, y}, {w, y - b}, {w, y + b}},
     {{x, h}, {x + a, h}, {x - a, h}},
     {{0, y}, {0, y + b}, {0, y - b}}});
}

auto PHOTO::PATH::line(double x, double y, double wide) -> Path {
  const double length = std::hypot(x, y);
  if (!(length > 0 && wide > 0)) return {};
  const double a = -y / length * wide / 2, b = x / length * wide / 2;
  return ::plain({{-a, -b}, {x - a, y - b}, {x + a, y + b}, {a, b}});
}

auto PHOTO::PATH::polygon(double w, double h, Whole sides, double depth)
  -> Path {
  if (!(w > 0 && h > 0) || sides < 3) return {};
  const Flag star = depth < 1;
  const Whole count = star ? sides * 2 : sides;
  const double inner =
    std::max(depth, 0.0) * std::cos(std::numbers::pi / double(sides));
  Vector<Point> points;
  for (Whole place = 0; place < count; ++place) {
    const double angle =
      (2 * double(place) / double(count) - 0.5) * std::numbers::pi;
    const double reach = star && place % 2 != 0 ? inner : 1;
    points.push_back({reach * std::cos(angle), reach * std::sin(angle)});
  }
  return turned(::plain(points), ::spread(points, w, h));
}
