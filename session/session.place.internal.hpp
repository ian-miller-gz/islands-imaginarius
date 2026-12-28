// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.place.hpp"

namespace PHOTO::SESSION::PLACE {

struct Work {
  Whole document = 0;
  Vector<String> paths;
  PICTURE::Cell middle;
  PICTURE::Size canvas;
  Whole next = 0;
  Vector<Image> images;
  FILING::Answer answer = FILING::DONE;
};

auto turn(Work &work) -> Flag;

}  // namespace PHOTO::SESSION::PLACE
