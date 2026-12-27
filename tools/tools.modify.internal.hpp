// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "tools.modify.hpp"

namespace PHOTO::TOOLS::MODIFY {

using PICTURE::Channel;
using PICTURE::Cover;
using PICTURE::Window;

struct Plane {
  Window window;
  Whole shrink = 1, wide = 0, high = 0;
  Vector<std::int32_t> cells;
};

constexpr Whole LANES = 64;

struct Slab {
  Whole lines = 0;
  Vector<std::int32_t> cells;
};

auto widened(const Cover &cover, Float reach) -> Window;

void read(
  const Cover &cover, Integer y, Integer from, Integer to, Channel *row);

auto opened(
  const Cover &cover, const Window &window, Float gain, const Share &share,
  Plane &plane) -> Flag;

auto swept(
  Plane &plane, Flag down, Whole reach,
  const std::function<void(Slab &slab)> &work, const Share &share) -> Flag;

void boxed(Slab &slab, Whole width, Flag mean);

void weighed(Slab &slab, const Vector<Float> &weights);

void enlarged(
  const Plane &plane, Integer y, Integer from, Integer to, Channel *row);

using Tone =
  std::function<void(Integer y, Integer from, Integer to, Channel *row)>;

auto laid(
  const Cover &cover, const Window &window, const Tone &tone,
  const Share &share) -> Cover;

auto expanded(const Cover &cover, Float by, const Share &share) -> Cover;
auto contracted(const Cover &cover, Float by, const Share &share) -> Cover;
auto bordered(const Cover &cover, Float width, const Share &share) -> Cover;

auto smoothed(const Cover &cover, Float by, const Share &share) -> Cover;

}  // namespace PHOTO::TOOLS::MODIFY
