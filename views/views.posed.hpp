// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"
#include "views.trial.hpp"

namespace PHOTO::VIEWS::POSED {

using TRIAL::Answer, TRIAL::OPEN, TRIAL::WAIT, TRIAL::REFUSED;

auto open(Whole document, STRING::Hot whose, const TOOLS::POSE::Wish &wish)
  -> Answer;

void keep();

void show(const TOOLS::POSE::Lie &lie);

void show(PICTURE::Cell by);

void land(const String &act, Flag loose = false);

auto settle(const String &act, Flag loose = false) -> Flag;

auto drop() -> Flag;

void close();

namespace GET {

auto standing() -> Flag;

auto whose() -> STRING::Hot;

auto ready() -> Flag;

auto held() -> const TOOLS::POSE::Held &;

auto moves() -> Flag;

auto by() -> PICTURE::Cell;

}  // namespace GET

}  // namespace PHOTO::VIEWS::POSED
