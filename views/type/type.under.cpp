// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "../../session.hpp"
#include "type.box.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace LETTERS = RECIPE::LETTERS;

auto PHOTO::VIEWS::TYPING::turned(const PATH::Turn &turn, PATH::Point at)
  -> PATH::Point {
  return {
    turn.a * at.x + turn.c * at.y + turn.e,
    turn.b * at.x + turn.d * at.y + turn.f};
}

auto PHOTO::VIEWS::TYPING::inside(
  const PICTURE::Recipe &recipe, const FONTS::Laid &laid, PATH::Point at,
  double around) -> Flag {
  const PATH::Point own = turned(LETTERS::back(recipe), at);
  return std::ranges::any_of(laid.rows, [&](const FONTS::Row &row) {
    return own.x >= row.x - around && own.x <= row.x + row.w + around &&
           own.y >= row.y - laid.rise - around &&
           own.y <= row.y + laid.fall + around;
  });
}

auto PHOTO::VIEWS::TYPING::under(Whole document, PATH::Point at) -> Whole {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  for (const PICTURE::Layer &one : picture.layers | std::views::reverse) {
    if (one.form != PICTURE::TYPE || !one.rule) continue;
    if (!PICTURE::TREE::shown(picture, one)) continue;
    if (inside(*one.rule, LETTERS::laid(*one.rule), at, 0)) return one.number;
  }
  return 0;
}

auto PHOTO::VIEWS::TYPING::within(PATH::Point at, double around) -> Flag {
  if (inside(*act().rule, act().laid, at, around)) return true;
  if (corners().empty()) return false;
  const PATH::Point own = turned(LETTERS::back(*act().rule), at);
  const double wide = double(RECIPE::VECTOR::number(*act().rule, "wide"));
  const double tall =
    std::max(act().laid.rows.back().y + act().laid.fall, act().tall);
  return own.x >= -around && own.x <= wide + around && own.y >= -around &&
         own.y <= tall + around;
}
