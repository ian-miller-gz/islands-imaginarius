// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"
#include "../../work.hpp"

namespace PHOTO::VIEWS::RANGE {

namespace LIKE = TOOLS::RANGE;

constexpr STRING::Hot NAME = "range", TITLE = "act.range";

enum View { LINES, MASK, FILM };

struct Trial {
  Whole document = 0;
  std::shared_ptr<const PICTURE::Picture> read;
  LIKE::Rule asked, made;
  PICTURE::Selection after;
  Flag bare = false;
  View view = LINES;
  LENS::Sight before;
  Whole number = 0;
  Flag shows = false, works = false, lands = false;
  Flag chosen = false;
};

auto trial() -> Trial &;

auto begin() -> Flag;

auto sheet() -> const SHEET::Sheet &;

void show(const SHEET::Values &values);
void rest();
void land(const SHEET::Values &values);

auto drop() -> Flag;

auto job(const Trial &now) -> WORK::Job;

enum Way { NEW, ADD, TAKE };
auto way(Flag shift, Flag alt) -> Way;

void pick(PICTURE::Cell from, PICTURE::Cell to, Way way);

}  // namespace PHOTO::VIEWS::RANGE
