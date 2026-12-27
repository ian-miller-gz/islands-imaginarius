// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.figure.box.hpp"

#include <initializer_list>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto told(const PICTURE::Rule &rule, STRING::Hot id) -> double {
  return double(VECTOR::number(*rule, id));
}

auto with(
  PICTURE::Rule rule,
  std::initializer_list<std::pair<STRING::Hot, double>> numbers)
  -> PICTURE::Rule {
  for (const auto &[id, value] : numbers)
    rule = VECTOR::with(rule, id, {Float(value)});
  return rule;
}

}  // namespace

auto PHOTO::RECIPE::FIGURE::boxed(const PICTURE::Rule &rule) -> Box {
  const double w = ::told(rule, "w"), h = ::told(rule, "h");
  return {
    {::told(rule, "x") + w / 2, ::told(rule, "y") + h / 2},
    w,
    h,
    ::told(rule, "angle")};
}

auto PHOTO::RECIPE::FIGURE::seated(const PICTURE::Rule &rule, const Box &box)
  -> PICTURE::Rule {
  return ::with(
    rule, {{"x", box.middle.x - box.w / 2},
           {"y", box.middle.y - box.h / 2},
           {"w", box.w},
           {"h", box.h},
           {"angle", box.angle}});
}

auto PHOTO::RECIPE::FIGURE::scaled(
  const PICTURE::Rule &rule, const Scale &scale) -> PICTURE::Rule {
  if (!scale.even) return rule;
  return ::with(
    rule, {{"width", ::told(rule, "width") * scale.by},
           {"radius", ::told(rule, "radius") * scale.by}});
}
