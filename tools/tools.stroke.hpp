// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../work.hpp"
#include "tools.paint.hpp"

namespace PHOTO::TOOLS::STROKE {

constexpr Whole MOST = 5000;

struct Tip {
  Float size = 30;
  Float hardness = 0;
  Float spacing = 0;
  Float angle = 0;
  Float roundness = 100;
  Flag hard = false;
};

struct Place {
  Float x = 0, y = 0, pressure = 1;
  auto operator==(const Place &) const -> Flag = default;
};

struct Followed {
  Place at;
  Flag begun = false;
};

auto follow(
  Followed &followed, const Place &hand, Float smoothing, Float seconds)
  -> Place;

struct Stroke;

auto begin(
  const PICTURE::Picture &picture, const Tip &tip, const Paint &paint,
  PICTURE::Channel flow) -> std::shared_ptr<Stroke>;

void reach(Stroke &stroke, const Place &place);

void look(Stroke &stroke, const PICTURE::Window &seen);

auto owed(const Stroke &stroke) -> Whole;

auto covered(const Stroke &stroke) -> PICTURE::Cover;

auto turn(Stroke &stroke, const WORK::Share &share) -> const PICTURE::Picture &;

}  // namespace PHOTO::TOOLS::STROKE
