// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../work.hpp"

namespace PHOTO::SESSION::SAMPLE {

constexpr PICTURE::Size SIZE = {2400, 1600};

struct Names {
  String sky, sun, hills, ground, curves, grain, words;
};

auto picture(
  const Names &names, PICTURE::Size size = SIZE,
  const WORK::Share &share = WORK::alone()) -> PICTURE::Picture;

}  // namespace PHOTO::SESSION::SAMPLE
