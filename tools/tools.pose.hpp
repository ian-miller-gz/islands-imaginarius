// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../composite.hpp"
#include "../resample.hpp"
#include "../work.hpp"

namespace PHOTO::TOOLS::POSE {

struct Wish {
  Flag outline = false;
  Flag copy = false;
};

enum Taking {
  LAYERS,
  CHOSEN,
  LOOSE,
  OUTLINE
};

struct Lie {
  RESAMPLE::Way way;
  PICTURE::Reading reading = PICTURE::BICUBIC;
  std::optional<PICTURE::Cell> by;
  PICTURE::Window within;
  std::optional<PICTURE::Matrix> lie;
};

struct Held {
  PICTURE::Picture before;
  COMPOSITE::Levels rest;
  COMPOSITE::Levels body;
  PICTURE::Cell from;
  PICTURE::Window box;
  Taking taking = LAYERS;
  Flag copy = false;
  Vector<Whole> layers;
  Vector<PICTURE::Window> boxes;
};

auto taking(const PICTURE::Picture &picture, const Wish &wish) -> Taking;

auto barred(const PICTURE::Picture &picture, const Wish &wish, Flag even)
  -> PICTURE::Bar;

auto held(
  const PICTURE::Picture &picture, const COMPOSITE::Levels &levels,
  const Wish &wish, const WORK::Share &share) -> Held;

void ready(Held &held, Whole level, const WORK::Share &share);

auto moved(const Held &held, PICTURE::Cell by) -> Lie;

auto lie(const Held &held, const PICTURE::Matrix &lie, PICTURE::Reading reading)
  -> Lie;

auto laid(
  const Held &held, const Lie &lie, Whole level, const PICTURE::Window *view,
  const WORK::Share &share) -> PICTURE::Picture;

auto landed(
  const Held &held, const Lie &lie, const String &act, const WORK::Share &share)
  -> PICTURE::Edit;

auto loose(const Held &held, PICTURE::Cell by, const String &act)
  -> PICTURE::Edit;

}  // namespace PHOTO::TOOLS::POSE
