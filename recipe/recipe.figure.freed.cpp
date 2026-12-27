// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "recipe.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto coloured(const PICTURE::Rule &rule, STRING::Hot id, PICTURE::Colour colour)
  -> PICTURE::Rule {
  return VECTOR::with(
    rule, id,
    {Float(colour.red), Float(colour.green), Float(colour.blue),
     Float(colour.alpha)});
}

}  // namespace

auto PHOTO::RECIPE::FIGURE::pathed(
  const PICTURE::Rule &rule, const PHOTO::PATH::Path &path) -> PICTURE::Rule {
  const PHOTO::PATH::Point from = PHOTO::PATH::extent(path).from;
  const double x = std::floor(from.x), y = std::floor(from.y);
  const PHOTO::PATH::Path own =
    PHOTO::PATH::turned(path, PHOTO::PATH::Turn{.e = -x, .f = -y});
  const VECTOR::Look look = VECTOR::look(*rule);
  PICTURE::Rule made =
    RECIPE::made(PATH, {Float(x), Float(y)}, {PHOTO::PATH::written(own)});
  made = ::coloured(made, "fill", look.fill);
  made = ::coloured(made, "stroke", look.ink);
  made = VECTOR::with(made, "width", {Float(look.wide)});
  return VECTOR::with(made, "side", {Float(look.side)});
}

auto PHOTO::RECIPE::FIGURE::freed(
  const PICTURE::Rule &rule, const PHOTO::PATH::Turn &turn) -> PICTURE::Rule {
  const PICTURE::Rule made =
    pathed(rule, PHOTO::PATH::turned(VECTOR::path(*rule), turn));
  const double wide = VECTOR::look(*rule).wide * scale(turn).by;
  return VECTOR::with(made, "width", {Float(wide)});
}
