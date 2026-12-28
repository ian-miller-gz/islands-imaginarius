// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.modify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::MODIFY;
using PICTURE::SIDE;

constexpr Wide STEP = SIDE;

void summed(
  const Cover &cover, Plane &plane, Whole line, Float gain,
  Vector<Channel> &row) {
  const Whole by = plane.shrink;
  const Wide west = plane.window.from.x * Wide(by);
  const Wide north = (plane.window.from.y + Wide(line)) * Wide(by);
  std::int32_t *to = plane.cells.data() + line * plane.wide;
  row.resize(plane.wide * by);
  for (Whole y = 0; y < by; ++y) {
    read(cover, north + Wide(y), west, west + Wide(row.size()), row.data());
    for (Whole x = 0; x < plane.wide; ++x)
      for (Whole at = x * by; at < (x + 1) * by; ++at) to[x] += row[at];
  }
  for (Whole x = 0; x < plane.wide; ++x)
    to[x] = std::int32_t(Float(to[x]) * gain + 0.5f);
}

}  // namespace

auto PHOTO::TOOLS::MODIFY::widened(const Cover &cover, Float reach) -> Window {
  const Window box = PICTURE::box(cover);
  if (box.to.x <= box.from.x) return {};
  const Wide by = Wide(std::ceil(reach));
  const Wide wide = Wide(cover.size.w), high = Wide(cover.size.h);
  return {
    {std::max<Wide>(box.from.x - by, 0), std::max<Wide>(box.from.y - by, 0)},
    {std::min(box.to.x + by, wide), std::min(box.to.y + by, high)}};
}

void PHOTO::TOOLS::MODIFY::read(
  const Cover &cover, Wide y, Wide from, Wide to, Channel *row) {
  const Wide wide = Wide(cover.size.w), high = Wide(cover.size.h);
  const Wide line = std::clamp<Wide>(y, 0, high - 1);
  const Wide first = std::clamp<Wide>(from, 0, wide - 1);
  const Wide last = std::clamp<Wide>(to, first + 1, wide);
  for (Wide x = first; x < last; x = (x / STEP + 1) * STEP) {
    const Wide end = std::min((x / STEP + 1) * STEP, last);
    const PICTURE::Shade held =
      PICTURE::shade(cover, PICTURE::seat(cover.size, {x, line}));
    const Whole at = Whole(line % STEP * STEP + x % STEP);
    if (held == nullptr)
      std::fill(row + (x - from), row + (end - from), Channel{0});
    else
      std::copy_n(held->data() + at, end - x, row + (x - from));
  }
  if (first > from) std::fill(row, row + (first - from), row[first - from]);
  if (to > last)
    std::fill(row + (last - from), row + (to - from), row[last - from - 1]);
}

auto PHOTO::TOOLS::MODIFY::opened(
  const Cover &cover, const Window &window, Float gain, const Share &share,
  Plane &plane) -> Flag {
  const Wide by = Wide(plane.shrink);
  const auto up = [&](Wide one) { return (one + by - 1) / by; };
  plane.window = {
    {window.from.x / by, window.from.y / by},
    {up(window.to.x), up(window.to.y)}};
  plane.wide = Whole(plane.window.to.x - plane.window.from.x);
  plane.high = Whole(plane.window.to.y - plane.window.from.y);
  plane.cells.assign(plane.wide * plane.high, 0);
  return share((plane.high + LANES - 1) / LANES, [&](Whole part) {
    Vector<Channel> row;
    const Whole last = std::min((part + 1) * LANES, plane.high);
    for (Whole y = part * LANES; y < last; ++y)
      ::summed(cover, plane, y, gain, row);
    return true;
  });
}
