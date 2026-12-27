// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "composite.hpp"

namespace PHOTO::COMPOSITE::JOIN {

constexpr Whole ROUNDING = 3;

enum Refusal { NONE, HIDDEN, LOCKED, NOTHING, MADE };

enum Way { INTO, STAMP, FLAT };

struct Answer {
  Refusal refusal = NONE;
  Whole layer = 0;
  Vector<Whole> layers;
  Whole into = 0;
  Way way = INTO;
  STRING::Hot act = "";
};

auto down(const PICTURE::Picture &picture, Whole layer) -> Answer;

auto chosen(const PICTURE::Picture &picture) -> Answer;

auto merged(const PICTURE::Picture &picture) -> Answer;

auto visible(const PICTURE::Picture &picture) -> Answer;

auto stamped(const PICTURE::Picture &picture) -> Answer;

auto flat(const PICTURE::Picture &picture) -> Answer;

struct Work {
  PICTURE::Picture before, joined;
  Answer answer;
  Vector<PICTURE::Tile> tiles;
  Vector<PICTURE::Channel> moved;
  PICTURE::Edit edit;
  std::shared_ptr<const PICTURE::Beyond> beyond;
  Flag rebased = false;
};

auto begin(const PICTURE::Picture &picture, const Answer &answer) -> Work;

auto turn(Work &work, const WORK::Share &share) -> Flag;

auto done(Work &work) -> PICTURE::Edit;

auto altered(const Work &work) -> Flag;

}  // namespace PHOTO::COMPOSITE::JOIN
