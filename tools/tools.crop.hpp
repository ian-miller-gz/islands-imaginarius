// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.handles.hpp"

namespace PHOTO::TOOLS::CROP {

using PICTURE::Spot;

struct Crop {
  Spot middle;
  double w = 1, h = 1;
  double angle = 0;
  auto operator==(const Crop &) const -> Flag = default;
};

auto whole(PICTURE::Size size) -> Crop;

auto box(const Crop &crop) -> HANDLES::Box;

constexpr double STEEP = 45;

auto pulled(
  const Crop &start, HANDLES::Part part, Spot from, Spot to, double ratio,
  const HANDLES::Chord &chord) -> Crop;

auto drawn(Spot from, Spot to, double ratio) -> Crop;

auto straightened(Spot from, Spot to) -> double;

struct Lie {
  Spot seat;
  Spot middle;
  double angle = 0;
  auto operator==(const Lie &) const -> Flag = default;
};

auto beneath(const Lie &lie, Spot at) -> Spot;

auto above(const Lie &lie, Spot at) -> Spot;

auto slid(const Crop &start, Spot by, PICTURE::Size size) -> Crop;

auto fitted(const Crop &crop, PICTURE::Size size) -> Crop;

auto largest(const Crop &crop, PICTURE::Size size) -> Flag;

auto leaned(const Crop &start, double angle, PICTURE::Size size) -> Crop;

auto shaped(const Crop &start, double ratio, PICTURE::Size size) -> Crop;

auto seated(const Crop &crop, PICTURE::Size size) -> Crop;

auto even(const Crop &crop) -> Crop;

auto want(const Crop &crop) -> RESAMPLE::FRAMES::Want;

}  // namespace PHOTO::TOOLS::CROP
