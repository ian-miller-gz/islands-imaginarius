// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "type.box.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TYPING::act;
namespace LETTERS = RECIPE::LETTERS;

constexpr double LEAST = 8;

auto wide() -> double {
  return double(RECIPE::VECTOR::number(*act().rule, "wide"));
}

auto away(PATH::Point one, PATH::Point other) -> double {
  return std::hypot(one.x - other.x, one.y - other.y);
}

auto between(PATH::Point one, PATH::Point other) -> PATH::Point {
  return {(one.x + other.x) / 2, (one.y + other.y) / 2};
}

void put(const PICTURE::Rule &rule) {
  if (*rule == *act().rule) return;
  act().rule = rule;
  TYPING::refresh();
}

void boxed(PATH::Point from, PATH::Point to) {
  const double x = std::round(std::min(from.x, to.x));
  const double y = std::round(std::min(from.y, to.y));
  const double wide = std::round(std::max(std::abs(to.x - from.x), ::LEAST));
  act().tall = std::abs(to.y - from.y);
  PICTURE::Rule rule = RECIPE::VECTOR::with(act().rule, "x", {Float(x)});
  rule = RECIPE::VECTOR::with(rule, "y", {Float(y)});
  ::put(RECIPE::VECTOR::with(rule, "wide", {Float(wide)}));
}

void widened(
  const PICTURE::Rule &start, Integer side, PATH::Point by) {
  const PATH::Turn turn = LETTERS::turn(*start);
  const double before = double(RECIPE::VECTOR::number(*start, "wide"));
  const double along = by.x * turn.a + by.y * turn.b;
  const double wide =
    std::round(std::max(before + along * double(side), ::LEAST));
  const PICTURE::Rule made =
    LETTERS::said(start, LETTERS::TEXT, act().edit.now.words);
  const PICTURE::Rule sized =
    RECIPE::VECTOR::with(made, "wide", {Float(wide)});
  if (side > 0) return ::put(sized);
  const double off = before - wide;
  ::put(RECIPE::VECTOR::moved(
    sized, Float(off * turn.a), Float(off * turn.b)));
}

}  // namespace

auto PHOTO::VIEWS::TYPING::corners() -> Vector<PATH::Point> {
  if (!act().rule || ::wide() <= 0) return {};
  const FONTS::Laid &laid = act().laid;
  const double east = ::wide();
  const double south = std::max(laid.rows.back().y + laid.fall, act().tall);
  const PATH::Turn turn = LETTERS::turn(*act().rule);
  return {
    turned(turn, {0, 0}), turned(turn, {east, 0}), turned(turn, {east, south}),
    turned(turn, {0, south})};
}

auto PHOTO::VIEWS::TYPING::side(PATH::Point at, double around) -> Integer {
  const Vector<PATH::Point> box = corners();
  if (box.empty()) return 0;
  if (::away(at, ::between(box[0], box[3])) <= around) return -1;
  return ::away(at, ::between(box[1], box[2])) <= around ? 1 : 0;
}

void PHOTO::VIEWS::TYPING::pulled(
  const Side &side, PATH::Point to, double around) {
  if (side.side != 0)
    return ::widened(
      side.start, side.side, {to.x - side.from.x, to.y - side.from.y});
  if (act().tall > 0 || ::away(side.from, to) > around) ::boxed(side.from, to);
}
