// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../session.hpp"
#include "views.leaving.hpp"

namespace PHOTO::VIEWS::LEAVING {

struct Standing {
  Whole document = 0;
  const Work *work = nullptr;
  Flag quitting = false;
  Flag saving = false;
  Flag ending = false;
  Vector<Whole> rest;
  Vector<Whole> dropped;
  Vector<const Work *> passed;
  Flag due = false;
};

auto standing() -> Standing &;

auto stands() -> Flag;

void ask(Whole document, Flag quitting);

void ask(const Work &work);

void begin();

void onward();

void next();

void follow();

void shut(Whole document, JOURNAL::Cause cause);

}  // namespace PHOTO::VIEWS::LEAVING
