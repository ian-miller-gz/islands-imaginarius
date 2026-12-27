// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::SESSION::RECENT {

struct Fact {
  String path;
  PICTURE::Size size;
};

auto read(const String &path, Fact &fact) -> Flag;

void look();

namespace GET {

auto facts() -> const Vector<Fact> &;

}  // namespace GET

}  // namespace PHOTO::SESSION::RECENT
