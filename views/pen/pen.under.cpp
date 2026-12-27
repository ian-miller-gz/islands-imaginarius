// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <ranges>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;

auto covers(const PICTURE::Recipe &recipe, PATH::Point at, double within)
  -> Flag {
  const PATH::Path path = RECIPE::VECTOR::path(recipe);
  if (PATH::near(path, at, within).part != PATH::NOTHING) return true;
  const Integer x = Integer(std::floor(at.x)), y = Integer(std::floor(at.y));
  Vector<Float> cell(1, 0.0f);
  PATH::cover(
    PATH::edges(PATH::flat(path)), PATH::NONZERO, {{x, y}, {x + 1, y + 1}},
    false, cell);
  return cell.front() > 0;
}

}  // namespace

auto PHOTO::VIEWS::PEN::under(const Pull &pull) -> Whole {
  const PICTURE::Picture &picture = SESSION::DOCUMENTS::GET::picture(pull.document);
  const PATH::Point at = PEN::placed(pull.from);
  for (const PICTURE::Layer &one : picture.layers | std::views::reverse) {
    if (one.form != PICTURE::SHAPE || !one.rule) continue;
    if (!PICTURE::TREE::shown(picture, one.number)) continue;
    if (::covers(*one.rule, at, PEN::within(pull.region))) return one.number;
  }
  return 0;
}
