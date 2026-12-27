// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.hpp"

namespace PHOTO::PICTURE {

enum Kind { LAID, STACKED, FRAMED, SELECTED, PIECED, SWATCHED, GRIDDED, NOTED };

struct Edit {
  Kind kind = LAID;
  Picture before, after;
  Cell corner;
  String act;
};

auto edit(Kind kind, const Picture &before, Picture after, String act = "")
  -> Edit;

auto none(const Edit &edit) -> Flag;

void aim(Picture &picture, Whole aimed, Vector<Whole> chosen, Face face);

void aim(Picture &picture, const Picture &from);

struct Touch {
  Whole layer = 0;
  Vector<Whole> tiles;
  Face face = BODY;
};

auto touched(const Picture &before, const Picture &after) -> Vector<Touch>;

}  // namespace PHOTO::PICTURE
