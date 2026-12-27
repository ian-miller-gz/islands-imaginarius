// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "recipe.vector.hpp"

auto PHOTO::RECIPE::VECTOR::look(const PICTURE::Recipe &recipe) -> Look {
  const Figure *one = figure(recipe.name);
  if (one == nullptr) return {};
  Look look{colour(recipe, "fill"), colour(recipe, "stroke")};
  look.wide = double(number(recipe, "width"));
  look.side = PATH::Side(Whole(number(recipe, "side")));
  if (SHEET::find(one->sheet, "smooth") != PHOTO::NONE)
    look.smooth = number(recipe, "smooth") != 0;
  return look;
}

auto PHOTO::RECIPE::VECTOR::path(const PICTURE::Recipe &recipe) -> PATH::Path {
  const Figure *one = figure(recipe.name);
  return one ? one->path(recipe) : PATH::Path{};
}

auto PHOTO::RECIPE::VECTOR::reach(const PICTURE::Recipe &recipe)
  -> PICTURE::Window {
  const PATH::Flat flat = PATH::flat(path(recipe));
  const Look look = VECTOR::look(recipe);
  PICTURE::Window box = PATH::box(flat);
  if (box.to.x <= box.from.x) return {};
  if (look.ink.alpha == 0 || look.wide <= 0) return box;
  const PATH::Pen pen{look.side == PATH::MIDDLE ? look.wide : 2 * look.wide};
  const PICTURE::Window edge =
    PATH::box(PATH::stroked(path(recipe), pen, 0.05));
  box.from = {
    std::min(box.from.x, edge.from.x), std::min(box.from.y, edge.from.y)};
  box.to = {std::max(box.to.x, edge.to.x), std::max(box.to.y, edge.to.y)};
  return box;
}

auto PHOTO::RECIPE::VECTOR::moved(const PICTURE::Rule &rule, Float x, Float y)
  -> PICTURE::Rule {
  const PICTURE::Rule once = with(rule, "x", {number(*rule, "x") + x});
  return with(once, "y", {number(*rule, "y") + y});
}

auto PHOTO::RECIPE::VECTOR::turned(
  const PICTURE::Rule &rule, const PATH::Turn &turn) -> PICTURE::Rule {
  const Flag still = turn.a == 1 && turn.b == 0 && turn.c == 0 && turn.d == 1;
  if (still) return moved(rule, Float(turn.e), Float(turn.f));
  const Figure *one = figure(rule->name);
  return one && one->turned ? one->turned(rule, turn) : nullptr;
}
