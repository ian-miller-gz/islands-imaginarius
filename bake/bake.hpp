// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../composite.hpp"
#include "../recipe.hpp"

namespace PHOTO::BAKE {

struct Want {
  PICTURE::Rule rule;
  Flag kept = false;
  PICTURE::Blend blend = PICTURE::NORMAL;
  PICTURE::Channel opacity = PALETTE::WHOLE;
  std::shared_ptr<const COMPOSITE::Levels> under;
  RECIPE::Gather gather = nullptr;
  PICTURE::Window part = {};
};

struct Work;

auto begin(
  const PICTURE::Picture &picture, const Want &want,
  const PICTURE::Window *view = nullptr) -> std::shared_ptr<Work>;

auto parts(const Work &work) -> Whole;

auto turn(Work &work, Whole part) -> Flag;

auto done(Work &work) -> PICTURE::Picture;

}  // namespace PHOTO::BAKE
