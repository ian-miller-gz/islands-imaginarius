// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "../recipe.hpp"
#include "../tools.hpp"
#include "sample.rules.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::SAMPLE;
namespace VECTOR = RECIPE::VECTOR;

constexpr Float WEST = 0.135f, NORTH = 0.255f, TALL = 0.125f;
constexpr Float PADDED = 0.045f, THICK = 0.0045f, ROUND = 0.016f;
constexpr Float APART = 20.0f;
constexpr STRING::Hot SHADOW = "style.shadow";
constexpr Float DARK = 60.0f;
const SHEET::Values CREAM = {255, 236, 208, 255};
const SHEET::Values PEACH = {255, 206, 176, 255};

auto worded(const String &words, const FONTS::Face &face, Float high) -> Rule {
  Rule rule = RECIPE::LETTERS::rule(words, face, high * ::WEST, high * ::NORTH);
  rule = VECTOR::with(rule, "size", {std::max(high * ::TALL, 1.0f)});
  rule = VECTOR::with(rule, "tracking", {::APART});
  return VECTOR::with(rule, "fill", ::PEACH);
}

auto shadow(Size size) -> Rule {
  const SHEET::Values rested =
    RECIPE::STYLE::rested(RECIPE::row(::SHADOW)->sheet, size);
  return valued(::SHADOW, rested, "opacity", ::DARK);
}

auto roomed(const Window &box, Float high) -> Window {
  const Integer room = Integer(std::lround(high * ::PADDED));
  return {
    {box.from.x - room, box.from.y - room}, {box.to.x + room, box.to.y + room}};
}

auto framed(const Window &box, Float high) -> Rule {
  Rule rule = RECIPE::made(
    RECIPE::FIGURE::RECTANGLE,
    {Float(box.from.x), Float(box.from.y), Float(box.to.x - box.from.x),
     Float(box.to.y - box.from.y)});
  rule = VECTOR::with(rule, "fill", {0, 0, 0, 0});
  rule = VECTOR::with(rule, "stroke", ::CREAM);
  rule =
    VECTOR::with(rule, "width", {std::max(std::round(high * ::THICK), 1.0f)});
  return VECTOR::with(rule, "radius", {high * ::ROUND});
}

}  // namespace

auto PHOTO::SAMPLE::titled(
  const Picture &picture, const Names &names, const FONTS::Face &face,
  const WORK::Share &share) -> Picture {
  const Float high = Float(picture.size.h);
  const Rule words = ::worded(names.words, face, high);
  const Window box = VECTOR::reach(*words);
  const Window room = ::roomed(box, high);
  Picture made = TOOLS::VECTOR::added(
    picture, SHAPE, names.frame, ::framed(room, high), share);
  const Whole frame = made.aimed;
  made = TOOLS::VECTOR::added(made, TYPE, names.words, words, share);
  const Whole word = made.aimed;
  made.layers[place(made, word)].effects = {::shadow(picture.size)};
  Layer glow = STACK::blank(made);
  glow.facts.name = names.glow;
  glow.tiles = glowing(picture.size, box, room);
  made = STACK::added(made, glow).after;
  const Whole lit = made.aimed;
  made = STACK::clipped(made, lit, true).after;
  made = STACK::grouped(made, {frame, word, lit}).after;
  made.layers[place(made, made.aimed)].facts.name = names.title;
  return made;
}
