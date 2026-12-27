// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <array>

#include "tools.modify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::MODIFY;
using Line = std::array<std::int32_t, LANES>;

struct Stand {
  std::int32_t *first = nullptr;
  Whole lanes = 0, lane = 1, line = 1;
};

auto stand(Plane &plane, Flag down, Whole part) -> Stand {
  const Whole from = part * LANES;
  const Whole lanes = std::min(LANES, (down ? plane.wide : plane.high) - from);
  if (down) return {plane.cells.data() + from, lanes, 1, plane.wide};
  return {plane.cells.data() + from * plane.wide, lanes, plane.wide, 1};
}

void taken(const Stand &from, Whole lines, Whole reach, Slab &to) {
  to.lines = lines + 2 * reach;
  to.cells.resize(to.lines * LANES);
  for (Whole y = 0; y < to.lines; ++y) {
    const Whole at = std::min(std::max(y, reach) - reach, lines - 1);
    const std::int32_t *source = from.first + at * from.line;
    std::int32_t *line = to.cells.data() + y * LANES;
    for (Whole n = 0; n < from.lanes; ++n) line[n] = source[n * from.lane];
  }
}

void put(const Slab &from, Whole lines, const Stand &to) {
  for (Whole y = 0; y < lines; ++y) {
    const std::int32_t *line = from.cells.data() + y * LANES;
    std::int32_t *cells = to.first + y * to.line;
    for (Whole n = 0; n < to.lanes; ++n) cells[n * to.lane] = line[n];
  }
}

void added(const std::int32_t *line, Line &total) {
  for (Whole n = 0; n < LANES; ++n) total[n] += line[n];
}

}  // namespace

auto PHOTO::TOOLS::MODIFY::swept(
  Plane &plane, Flag down, Whole reach,
  const std::function<void(Slab &slab)> &work, const Share &share) -> Flag {
  const Whole lines = down ? plane.high : plane.wide;
  const Whole lanes = down ? plane.wide : plane.high;
  return share((lanes + LANES - 1) / LANES, [&](Whole part) {
    const Stand stand = ::stand(plane, down, part);
    Slab slab;
    ::taken(stand, lines, reach, slab);
    work(slab);
    ::put(slab, lines, stand);
    return true;
  });
}

void PHOTO::TOOLS::MODIFY::boxed(Slab &slab, Whole width, Flag mean) {
  Line total{}, old{};
  const Float by = 1.0f / Float(width);
  std::int32_t *cells = slab.cells.data();
  for (Whole y = 0; y + 1 < width; ++y) ::added(cells + y * LANES, total);
  slab.lines -= width - 1;
  for (Whole y = 0; y < slab.lines; ++y) {
    std::int32_t *line = cells + y * LANES;
    ::added(line + (width - 1) * LANES, total);
    std::copy_n(line, LANES, old.data());
    for (Whole n = 0; n < LANES; ++n)
      line[n] = mean ? std::int32_t(Float(total[n]) * by + 0.5f) : total[n];
    for (Whole n = 0; n < LANES; ++n) total[n] -= old[n];
  }
}

void PHOTO::TOOLS::MODIFY::weighed(Slab &slab, const Vector<Float> &weights) {
  slab.lines -= weights.size() - 1;
  for (Whole y = 0; y < slab.lines; ++y) {
    std::int32_t *line = slab.cells.data() + y * LANES;
    std::array<Float, LANES> total{};
    for (Whole at = 0; at < weights.size(); ++at)
      for (Whole n = 0; n < LANES; ++n)
        total[n] += weights[at] * Float(line[at * LANES + n]);
    for (Whole n = 0; n < LANES; ++n) line[n] = std::int32_t(total[n] + 0.5f);
  }
}
