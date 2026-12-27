// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.pose.hpp"

namespace PHOTO::TOOLS::POSE {

auto bodied(const PICTURE::Picture &picture, const PICTURE::Layer &layer)
  -> Flag;
auto veiled(const PICTURE::Picture &picture, const PICTURE::Layer &layer)
  -> Flag;

auto spanned(const PICTURE::Picture &picture) -> Vector<Whole>;

void layered(
  Held &held, const COMPOSITE::Levels &levels, const WORK::Share &share);

void outlined(Held &held, const COMPOSITE::Levels &levels);
void picked(Held &held, const WORK::Share &share);

auto twinned(PICTURE::Picture picture) -> PICTURE::Picture;

auto whole(const Held &held, const Lie &lie, const WORK::Share &share)
  -> PICTURE::Picture;

auto edged(const PICTURE::Layer &layer) -> Flag;

auto drawn(const PICTURE::Tiles &tiles, const WORK::Share &share)
  -> PICTURE::Window;

auto joined(const PICTURE::Window &one, const PICTURE::Window &other)
  -> PICTURE::Window;

auto reach(const PICTURE::Layer &layer) -> PICTURE::Window;

void redrawn(
  PICTURE::Picture &picture, const Vector<Whole> &layers, const Lie &lie,
  const WORK::Share &share);

}  // namespace PHOTO::TOOLS::POSE
