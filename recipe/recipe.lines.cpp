// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <map>
#include <utility>

#include "recipe.blur.hpp"
#include "recipe.lines.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::LINES;
using RECIPE::Field;
using RECIPE::Reader;

constexpr Whole HALO = 18;
constexpr double WIDE = 40;

struct Part {
  Vector<Path> paths;
  Vector<PICTURE::Cell> pixels;
};
using Key = std::pair<Whole, Integer>;

void put(Field &to, PICTURE::Cell pixel, const Path &path, const Four &made) {
  const auto &[from, last] = to.window;
  const Whole at =
    Whole(pixel.y - from.y) * Whole(last.x - from.x) + Whole(pixel.x - from.x);
  const Float alpha = Float(made[3]);
  const Float more =
    path.length > ::WIDE ? RECIPE::BLUR::grain(pixel.x, pixel.y) * alpha : 0.0f;
  to.red[at] = Float(made[0]) + more;
  to.green[at] = Float(made[1]) + more;
  to.blue[at] = Float(made[2]) + more;
  to.alpha[at] = alpha;
}

auto stepped(const Way &way) -> Vector<Vector<Step>> {
  Vector<Vector<Step>> made(1);
  for (Whole count = 1; count <= Whole(SHORT) * way.finer; ++count) {
    made.emplace_back();
    for (Whole at = 0; at < count; ++at)
      made.back().push_back(way.step((double(at) + 0.5) / double(count) - 0.5));
  }
  return made;
}

auto walked(
  const Field &near, const Spot &middle, const Vector<Step> &steps,
  PICTURE::Cell pixel) -> Four {
  const Spot away{double(pixel.x) - middle.x, double(pixel.y) - middle.y};
  Four sum = {};
  for (const Step &step : steps) {
    const Spot at{
      middle.x + step.cosine * away.x - step.sine * away.y + step.shift.x,
      middle.y + step.sine * away.x + step.cosine * away.y + step.shift.y};
    const auto colour = sampled(near, at);
    for (Whole one = 0; one < 4; ++one) sum[one] += colour[one];
  }
  for (double &one : sum) one /= double(steps.size());
  return sum;
}

auto parted(Reader &from, const Way &way, Field &to) -> std::map<Key, Part> {
  Field near;
  read(from, 0, RECIPE::BLUR::grown(to.window, 0, ::HALO), near);
  const Vector<Vector<Step>> steps = ::stepped(way);
  std::map<Key, Part> parts;
  for (Integer y = to.window.from.y; y < to.window.to.y; ++y)
    for (Integer x = to.window.from.x; x < to.window.to.x; ++x) {
      const Path path = way.path({double(x), double(y)});
      if (path.length <= SHORT) {
        const double count = std::round(path.length * double(way.finer));
        ::put(
          to, {x, y}, path,
          ::walked(
            near, way.middle, steps[std::max<Whole>(Whole(count), 1)], {x, y}));
        continue;
      }
      const double strip = std::floor(path.line / double(STRIP));
      Part &part = parts[{path.band, Integer(strip)}];
      part.paths.push_back(path);
      part.pixels.push_back({x, y});
    }
  return parts;
}

}  // namespace

void PHOTO::RECIPE::LINES::averaged(Reader &from, const Way &way, Field &to) {
  for (const auto &[key, part] : ::parted(from, way, to)) {
    const Table table = LINES::table(from, way, key.first, extent(part.paths));
    for (Whole at = 0; at < part.paths.size(); ++at)
      ::put(to, part.pixels[at], part.paths[at], mean(table, part.paths[at]));
  }
}
