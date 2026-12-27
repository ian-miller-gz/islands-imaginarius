// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../type.hpp"
#include "recipe.vector.hpp"

namespace PHOTO::RECIPE::LETTERS {

enum Word { TEXT, FAMILY, STYLE, PLACE, WORDS };

auto rule(const String &words, const FONTS::Face &face, Float x, Float y)
  -> PICTURE::Rule;

auto said(const PICTURE::Rule &rule, Word word, const String &text)
  -> PICTURE::Rule;

auto faced(const PICTURE::Rule &rule, const FONTS::Face &face) -> PICTURE::Rule;

auto aligned(const PICTURE::Rule &rule, FONTS::Align align) -> PICTURE::Rule;

auto stands(const PICTURE::Recipe &recipe) -> Flag;

auto laid(const PICTURE::Recipe &recipe) -> FONTS::Laid;

auto turned(const PICTURE::Rule &rule, const PATH::Turn &turn) -> PICTURE::Rule;

auto turn(const PICTURE::Recipe &recipe) -> PATH::Turn;

auto back(const PICTURE::Recipe &recipe) -> PATH::Turn;

}  // namespace PHOTO::RECIPE::LETTERS
