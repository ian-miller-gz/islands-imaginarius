// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include "../../session.hpp"
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::PEN {

using TOOLS::PEN::Hand;

constexpr STRING::Hot PEN = "pen", DIRECT = "direct";
constexpr STRING::Hot NAME = "points";

struct Act {
  Whole document = 0;
  Whole layer = 0;
  PICTURE::Rule read;
  Hand hand;
  Hand start;
  Flag fresh = false;
  Flag pulls = false;
  Flag due = false;
  Flag shown = false;
  Flag worn = false;
  Flag framing = false;
  PATH::Point from, to;
  String act;
};
auto act() -> Act &;

auto hand() -> STRING::Hot;

void follow();

void change(const String &act);

void wear(const PICTURE::Rule &rule);

void turn();

void drop();

auto waits() -> Flag;

auto grows() -> Flag;

auto end() -> Flag;

auto remove() -> Flag;

auto within(Whole region) -> double;

auto placed(VIEWPORT::Point at) -> PATH::Point;

auto under(const PRESS::Pull &pull) -> Whole;

auto sheet() -> const SHEET::Sheet &;
auto acts() -> const SHEET::Sheet &;
auto got() -> SHEET::Values;
void set(const SHEET::Values &values);

auto shapes() -> Flag;

auto named(Whole document) -> String;

auto dressed() -> PICTURE::Rule;

auto grounded(PICTURE::Picture picture) -> PICTURE::Picture;

void stroke(Whole document, const PICTURE::Rule &rule);

void acted(std::string_view field);

}  // namespace PHOTO::VIEWS::PEN
