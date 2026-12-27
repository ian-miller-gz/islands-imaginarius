// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "tools.fill.hpp"

namespace PHOTO::TOOLS::WAND {

using Choice = FILL::Choice;

enum Way {
  PRESS,
  GROW,
  SIMILAR
};

struct Work {
  PICTURE::Picture picture;
  Choice choice;
  Way way = PRESS;
  PICTURE::SEARCH::Work search;
  PICTURE::Cover found;
  Flag made = false;
};

auto begin(
  const PICTURE::Picture &picture, PICTURE::Cell at, const Choice &choice)
  -> Work;

auto begin(const PICTURE::Picture &picture, const Choice &choice, Way way)
  -> Work;

auto turn(Work &work, Whole tiles, const WORK::Share &share = WORK::alone())
  -> Flag;

auto done(Work &work) -> PICTURE::Cover;

auto smoothed(const PICTURE::Mask &mask, const WORK::Share &share)
  -> PICTURE::Cover;

auto like(
  const PICTURE::Picture &picture, const Choice &choice, Flag every,
  const WORK::Share &share) -> PICTURE::Cover;

}  // namespace PHOTO::TOOLS::WAND
