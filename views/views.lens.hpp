// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::VIEWS::LENS {

enum Kind { NONE, GREY, FILM };

struct Sight {
  Kind kind = NONE;
  auto (*cover)(const PICTURE::Picture &picture)
    -> PICTURE::Selection = nullptr;
};

void show(Whole document, const Sight &sight);

namespace GET {

auto sight(Whole document) -> Sight;

}  // namespace GET

}  // namespace PHOTO::VIEWS::LENS
