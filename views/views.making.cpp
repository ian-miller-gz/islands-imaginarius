// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.making.hpp"

#include <utility>

#include "../work.hpp"

auto PHOTO::VIEWS::MAKING::begin(Whole document, Work work) -> Flag {
  auto &[note, large, turn, land, drop] = work;
  if (!large && turn()) {
    land();
    return true;
  }
  return WORK::ACTS::ask(
    {document,
     note,
     {.turn = std::move(turn),
      .land = std::move(land),
      .drop = std::move(drop)}});
}

auto PHOTO::VIEWS::MAKING::halt(Whole document) -> Flag {
  return WORK::ACTS::halt(document);
}

auto PHOTO::VIEWS::MAKING::GET::busy(Whole document) -> Flag {
  return WORK::ACTS::GET::busy(document);
}
