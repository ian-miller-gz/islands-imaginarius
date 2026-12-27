// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.fill.hpp"

namespace PHOTO::VIEWS::FILL {

constexpr Whole SHARE = 64;

using Made = std::shared_ptr<TOOLS::FILL::Work>;

struct Asked {
  Flag whole = false;
  PICTURE::Cell at;
  TOOLS::FILL::Choice where;
  All all;
  Made work;
  Whole frames = 0;
  Float since = 0.0f;
};

auto asked() -> Map<Whole, Asked> &;

void begin(Whole document);

void hand(Whole document, const Made &work);

void landed(Whole document, const Made &work);

void tell(const Told &told);

}  // namespace PHOTO::VIEWS::FILL
