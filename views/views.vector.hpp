// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"
#include "views.trial.hpp"

namespace PHOTO::VIEWS::VECTOR {

using TRIAL::Answer, TRIAL::OPEN, TRIAL::WAIT, TRIAL::REFUSED;

auto add(
  Whole document, PICTURE::Form form, const String &name,
  const PICTURE::Rule &rule) -> Answer;

auto change(Whole document, const PICTURE::Rule &rule, const String &name = "")
  -> Answer;

auto paint(Whole document, const PICTURE::Rule &rule) -> Answer;

void land(const String &act);

void drop();

namespace GET {

auto standing(Whole document) -> Flag;

auto rule() -> PICTURE::Rule;

}  // namespace GET

}  // namespace PHOTO::VIEWS::VECTOR
