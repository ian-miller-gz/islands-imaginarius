// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "tools.paint.hpp"

namespace PHOTO::TOOLS::FILL {

constexpr Whole MOST = 255;

struct Choice {
  Whole tolerance = 0;
  Flag every = false;
  Flag corners = false;
  Flag shown = false;
  Flag smooth = true;
  Whole sample = 1;
  auto operator==(const Choice &) const -> Flag = default;
};

struct Work {
  PICTURE::Picture picture;
  PICTURE::Picture before;
  Paint paint;
  PICTURE::SEARCH::Reader reader;
  PICTURE::SEARCH::Work search;
  PICTURE::Mask region;
  PICTURE::Colour pressed;
  Whole tolerance = 0;
  Flag smooth = false, found = false, made = false;
  Vector<Whole> due;
  Whole next = 0;
  Vector<PICTURE::Patch> patches;
  Whole laid = 0;
};

auto fringed(
  const PICTURE::Mask &region, const PICTURE::SEARCH::Reader &read,
  PICTURE::Colour pressed, Whole tolerance, Whole tile) -> PICTURE::Shade;

auto fringed(
  const PICTURE::Mask &region, const PICTURE::SEARCH::Reader &read,
  PICTURE::Colour pressed, Whole tolerance) -> PICTURE::Cover;

auto reached(const PICTURE::Mask &region) -> Vector<Whole>;

auto begin(
  const PICTURE::Picture &picture, PICTURE::Cell at, const Choice &choice,
  const Paint &paint) -> Work;

auto begin(const PICTURE::Picture &picture, const Paint &paint, Flag keep)
  -> Work;

auto turn(Work &work, Whole tiles, const WORK::Share &share = WORK::alone())
  -> Flag;

namespace GET {

auto made(const Work &work) -> Float;

}  // namespace GET

auto done(Work &work, const String &act = "") -> PICTURE::Edit;

}  // namespace PHOTO::TOOLS::FILL
