// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.hpp"

namespace PHOTO::VIEWS::SURFACE {

struct Sight {
  Whole document = 0;
  Whole level = 0;
  PICTURE::Window window;
};

using Lens = auto (*)(Whole document, const PICTURE::Picture &)
  -> PICTURE::Picture;

void lens(Lens seen);

auto show(
  Whole document, STRING::Hot whose, Whole region,
  const PICTURE::Picture &picture) -> Flag;

auto seen(Whole document, const PICTURE::Picture &picture) -> PICTURE::Picture;

auto followed(Whole document, Whole level) -> const COMPOSITE::Levels *;

namespace GET {

auto sight(Whole region) -> Sight;

auto levels(Whole document) -> const COMPOSITE::Levels &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::SURFACE
