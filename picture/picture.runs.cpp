// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdint>
#include <cstdlib>

#include "picture.runs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using Rule = auto (*)(Whole x, Whole y, Size size) -> Flag;

auto squared(Wide value) -> Wide { return value * value; }

auto circled(Whole x, Whole y, Size size) -> Flag {
  const Wide side = Wide(size.w);
  return side == 1 || ::squared(2 * Wide(x) + 1 - side) +
                          ::squared(2 * Wide(y) + 1 - side) <=
                        ::squared(side) - 2;
}

auto rounded(Whole x, Whole y, Size size) -> Flag {
  const Wide w = Wide(size.w), h = Wide(size.h);
  const Wide across = 2 * Wide(x) + 1 - w, down = 2 * Wide(y) + 1 - h;
  if (std::abs(across) <= 1 || std::abs(down) <= 1) return true;
  return ::squared(across * h) + ::squared(down * w) <= ::squared(w * h);
}

auto boxed(Whole, Whole, Size) -> Flag { return true; }

auto first(Whole from, Whole y, Size size, Rule rule) -> Whole {
  const Whole past = (size.w + 1) / 2;
  while (from < past && !rule(from, y, size)) ++from;
  while (from > 0 && rule(from - 1, y, size)) --from;
  return from;
}

auto figure(Cell from, Size size, const Window &window, Rule rule)
  -> Vector<Run> {
  Vector<Run> runs;
  const Wide south = std::min(window.to.y, from.y + Wide(size.h));
  Whole first = 0;
  for (Wide y = std::max(window.from.y, from.y); y < south; ++y) {
    first = ::first(first, Whole(y - from.y), size, rule);
    const Wide in = Wide(first);
    const Wide west = std::max(window.from.x, from.x + in);
    const Wide east = std::min(window.to.x, from.x + Wide(size.w) - in);
    if (west < east) runs.push_back({{west, y}, Whole(east - west)});
  }
  return runs;
}

}  // namespace

auto PHOTO::PICTURE::runs(const Tip &tip) -> Vector<Run> {
  const Size size{tip.size, tip.size};
  return ::figure({0, 0}, size, window(size), tip.round ? ::circled : ::boxed);
}

auto PHOTO::PICTURE::rectangle(Cell from, Size size, const Window &window)
  -> Vector<Run> {
  return ::figure(from, size, window, ::boxed);
}

auto PHOTO::PICTURE::ellipse(Cell from, Size size, const Window &window)
  -> Vector<Run> {
  return ::figure(from, size, window, ::rounded);
}
