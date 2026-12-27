// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.paint.hpp"

namespace PHOTO::TOOLS::CLONE {

enum Sample {
  CURRENT,
  BELOW,
  ALL
};

struct From {
  PICTURE::SEARCH::Reader reader;
  PICTURE::Size size;
  PICTURE::Cell by;
};

auto reader(PICTURE::Picture picture, Sample sample) -> PICTURE::SEARCH::Reader;

auto displaced(const From &from, PICTURE::Cell corner) -> PICTURE::Tile;

auto source(From from, PICTURE::Size size) -> Source;

}  // namespace PHOTO::TOOLS::CLONE
