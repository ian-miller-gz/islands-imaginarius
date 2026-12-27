// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.lines.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::LINES;

auto between(const Four &one, const Four &other, double part) -> Four {
  Four made;
  for (Whole at = 0; at < 4; ++at)
    made[at] = one[at] + (other[at] - one[at]) * part;
  return made;
}

auto sum(const Table &table, Integer line, double place) -> Four {
  const double at = place + 0.5 - double(table.extent.cell);
  const double low = std::floor(at);
  const Integer row = line * (table.extent.cells + 1);
  const Four *sums = table.sums.data() + row + Integer(low);
  return ::between(sums[0], sums[1], at - low);
}

auto along(const Table &table, Integer line, const Path &path) -> Four {
  const Four from = ::sum(table, line, path.from);
  Four made = ::sum(table, line, path.to);
  for (Whole at = 0; at < 4; ++at)
    made[at] = (made[at] - from[at]) / (path.to - path.from);
  return made;
}

}  // namespace

auto PHOTO::RECIPE::LINES::extent(const Vector<Path> &paths) -> Extent {
  Path least = paths.front(), most = least;
  for (const Path &path : paths) {
    least.line = std::min(least.line, path.line);
    least.from = std::min(least.from, path.from);
    most.line = std::max(most.line, path.line);
    most.to = std::max(most.to, path.to);
  }
  const Integer line = Integer(std::floor(least.line));
  const Integer cell = Integer(std::floor(least.from + 0.5));
  return {
    line, Integer(std::floor(most.line)) + 2 - line, cell,
    Integer(std::floor(most.to + 0.5)) + 1 - cell};
}

auto PHOTO::RECIPE::LINES::mean(const Table &table, const Path &path) -> Four {
  const double low = std::floor(path.line);
  const Integer line = Integer(low) - table.extent.line;
  return ::between(
    ::along(table, line, path), ::along(table, line + 1, path),
    path.line - low);
}
