// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include <island/gui/gui.hpp>

#include "../recipe.hpp"
#include "views.values.hpp"

namespace PHOTO::VIEWS::COUNTED {

enum Source { TARGET, BENEATH, SHOWN };

struct Answer {
  std::shared_ptr<const RECIPE::Count> count;
  Flag exact = false;
  Whole turn = 0;
};

auto count(Whole document, Source source, Whole layer = 0) -> Answer;

auto input(GUI::Handle page) -> Answer;

auto seeds(GUI::Handle page, const RECIPE::Row &row, VALUES::Standing &standing)
  -> VALUES::Told;

void close();

}  // namespace PHOTO::VIEWS::COUNTED
