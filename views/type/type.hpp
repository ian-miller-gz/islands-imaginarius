// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../recipe.hpp"
#include "../../views.hpp"
#include "type.edit.hpp"
#include "type.sought.hpp"

namespace PHOTO::VIEWS::TYPING {

constexpr STRING::Hot NAME = "type";

struct Act {
  Whole document = 0;
  Whole layer = 0;
  Edit edit;
  PICTURE::Rule rule;
  PICTURE::Rule first;
  FONTS::Laid laid;
  double tall = 0;
  Flag due = false;
  Flag shown = false;
  Flag ending = false;
  Float struck = 0.0f;
};

auto act() -> Act &;

auto clipped(const INPUT::KEYS::Event &event) -> Flag;

auto stands() -> Flag;

void begin(Whole document, PATH::Point at);

auto enter(Whole document, Whole layer) -> Flag;

void refresh();

void draw();

void stir();

void forget();

auto under(Whole document, PATH::Point at) -> Whole;

auto inside(
  const PICTURE::Recipe &recipe, const FONTS::Laid &laid, PATH::Point at,
  double around) -> Flag;

auto turned(const PATH::Turn &turn, PATH::Point at) -> PATH::Point;

auto sheet(Flag standing) -> const SHEET::Sheet &;
auto tool(Flag standing) -> const ROSTER::Tool &;

auto next() -> PICTURE::Rule &;

auto faced() -> Flag &;

auto current() -> PICTURE::Rule;

void give(const PICTURE::Rule &rule);

auto fresh() -> PICTURE::Rule;

auto got() -> SHEET::Values;
void set(const SHEET::Values &values);

auto word(const PICTURE::Recipe &recipe, RECIPE::LETTERS::Word word) -> String;

void family(const String &name);
void face(const FONTS::Face &face);

}  // namespace PHOTO::VIEWS::TYPING
