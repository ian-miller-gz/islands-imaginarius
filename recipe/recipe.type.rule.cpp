// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
}  // namespace

auto PHOTO::RECIPE::LETTERS::rule(
  const String &words, const FONTS::Face &face, Float x, Float y)
  -> PICTURE::Rule {
  return made(
    "type", {x, y}, {words, face.family, face.style, FONTS::written(face)});
}

auto PHOTO::RECIPE::LETTERS::said(
  const PICTURE::Rule &rule, Word word, const String &text) -> PICTURE::Rule {
  Vector<String> words = rule->words;
  words.resize(std::max<Whole>(words.size(), WORDS));
  words[word] = text;
  return made(rule->name, rule->values, std::move(words));
}

auto PHOTO::RECIPE::LETTERS::faced(
  const PICTURE::Rule &rule, const FONTS::Face &face) -> PICTURE::Rule {
  const String text = rule->words.empty() ? "" : rule->words.front();
  return made(
    rule->name, rule->values,
    {text, face.family, face.style, FONTS::written(face)});
}

auto PHOTO::RECIPE::LETTERS::back(const PICTURE::Recipe &recipe) -> PATH::Turn {
  const auto [a, b, c, d, e, f] = LETTERS::turn(recipe);
  const double area = a * d - b * c;
  if (area == 0) return {.e = -e, .f = -f};
  return {
    d / area,
    -b / area,
    -c / area,
    a / area,
    (c * f - d * e) / area,
    (b * e - a * f) / area};
}
