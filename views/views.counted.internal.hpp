// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.counted.hpp"

namespace PHOTO::VIEWS::COUNTED {

struct Question {
  Whole document = 0;
  Source source = TARGET;
  Whole layer = 0;
  auto operator==(const Question &) const -> Flag = default;
};

struct Asked {
  Question question;
  Answer answer;
  Flag stale = true;
  Whole lays = 0;
  Flag tried = false;
  Whole seen = 0;
  double since = -1.0;
};

auto asked() -> Vector<Asked> &;

auto found(const Question &question) -> Asked *;

auto subject(const Question &question) -> PICTURE::Picture;

void scaled(RECIPE::Count &count, Whole level);

auto pause(const Question &question) -> double;

void work();

}  // namespace PHOTO::VIEWS::COUNTED
