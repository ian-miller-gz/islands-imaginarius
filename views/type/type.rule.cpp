// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "../../session.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace LETTERS = RECIPE::LETTERS;
namespace COLOURS = SESSION::COLOURS;
using RECIPE::VECTOR::with;

constexpr std::array<STRING::Hot, 4> NUMBERS = {
  "size", "align", "leading", "tracking"};
constexpr STRING::Hot FILL = "fill";

struct Own {
  Flag set = false;
  PICTURE::Colour foreground;
};
Own own;

auto numbers(PICTURE::Colour colour) -> SHEET::Values {
  return {
    Float(colour.red), Float(colour.green), Float(colour.blue),
    Float(colour.alpha)};
}

auto dressed(PICTURE::Rule to, const PICTURE::Recipe &from) -> PICTURE::Rule {
  for (const STRING::Hot id : ::NUMBERS)
    to = with(to, id, {RECIPE::VECTOR::number(from, id)});
  to = with(to, ::FILL, ::numbers(RECIPE::VECTOR::colour(from, ::FILL)));
  for (const auto word : {LETTERS::FAMILY, LETTERS::STYLE, LETTERS::PLACE})
    to = LETTERS::said(to, word, TYPING::word(from, word));
  return to;
}

}  // namespace

auto PHOTO::VIEWS::TYPING::next() -> PICTURE::Rule & {
  static PICTURE::Rule rule =
    LETTERS::rule("", FONTS::first(*FONTS::book()), 0, 0);
  return rule;
}

auto PHOTO::VIEWS::TYPING::word(
  const PICTURE::Recipe &recipe, LETTERS::Word word) -> String {
  return Whole(word) < recipe.words.size() ? recipe.words[word] : "";
}

auto PHOTO::VIEWS::TYPING::faced() -> Flag & {
  static Flag chosen = false;
  return chosen;
}

auto PHOTO::VIEWS::TYPING::fresh() -> PICTURE::Rule {
  const PICTURE::Colour first = COLOURS::GET::first();
  ::own.set = ::own.set && ::own.foreground == first;
  if (!::own.set) next() = with(next(), ::FILL, ::numbers(first));
  return next();
}

auto PHOTO::VIEWS::TYPING::got() -> SHEET::Values {
  const PICTURE::Rule rule = current();
  const auto told = [&](STRING::Hot id) {
    return RECIPE::VECTOR::number(*rule, id);
  };
  SHEET::Values values = {told("size"), told("align")};
  for (const Float part : ::numbers(RECIPE::VECTOR::colour(*rule, ::FILL)))
    values.push_back(part);
  values.push_back(told("leading"));
  values.push_back(told("tracking"));
  return values;
}

void PHOTO::VIEWS::TYPING::set(const SHEET::Values &values) {
  const PICTURE::Rule before = current();
  PICTURE::Rule rule = with(before, "size", {values[0]});
  rule = LETTERS::aligned(rule, FONTS::Align(Whole(values[1])));
  rule = with(rule, ::FILL, {values.begin() + 2, values.begin() + 6});
  rule = with(rule, "leading", {values[6]});
  rule = with(rule, "tracking", {values[7]});
  if (*rule == *before) return;
  const auto ink = [](const PICTURE::Rule &one) {
    return RECIPE::VECTOR::colour(*one, ::FILL);
  };
  if (ink(rule) != ink(before)) ::own = {true, COLOURS::GET::first()};
  next() = ::dressed(next(), *rule);
  give(rule);
}
