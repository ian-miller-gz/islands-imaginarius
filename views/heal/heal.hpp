// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::HEAL {

constexpr STRING::Hot STAMP = "stamp", HEALING = "heal", SPOT = "spot";

auto sourced() -> Flag;

auto aligned() -> Flag;
auto sample() -> TOOLS::CLONE::Sample;

auto read(Whole onto, const TOOLS::CLONE::Look &look, PICTURE::Cell by)
  -> TOOLS::CLONE::From;

struct Mending {
  std::shared_ptr<TOOLS::STROKE::Stroke> stroke;
  std::optional<TOOLS::CLONE::From> from;
  TOOLS::CLONE::Sample sample = TOOLS::CLONE::CURRENT;
  Float size = 0;
  STRING::Hot act = "";
  std::shared_ptr<TOOLS::HEAL::Work> work;
};

auto mending() -> Mending &;

void made(Whole document);

}  // namespace PHOTO::VIEWS::HEAL
