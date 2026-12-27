// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "picture.tiles.hpp"

namespace PHOTO::PICTURE {

struct Strip {
  alignas(32) std::array<Float, SIDE * 4> red, green, blue, alpha;
  Cell from;
};

using Point = std::function<void(Strip &strip)>;

struct Recipe {
  String name;
  Vector<Float> values;
  Vector<String> words;
  Point point;
  auto operator==(const Recipe &other) const -> Flag;
};

using Rule = std::shared_ptr<const Recipe>;

void load(const Colour *from, Strip &strip);

void store(const Strip &strip, Colour *to);

}  // namespace PHOTO::PICTURE
