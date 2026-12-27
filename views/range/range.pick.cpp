// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "range.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Cell;
using PRESS::Pull;
using RANGE::trial;

struct Hand {
  Cell last;
  RANGE::LIKE::Samples before;
};
Hand hand;

auto once(PICTURE::SEARCH::Reader read) -> PICTURE::SEARCH::Reader {
  const auto held = std::make_shared<Map<Whole, PICTURE::Tile>>();
  return [held, read = std::move(read)](Whole tile) {
    const auto [at, fresh] = held->try_emplace(tile);
    if (fresh) at->second = read(tile);
    return at->second;
  };
}

auto stands() -> Flag {
  return std::string_view(FORM::GET::standing()) == RANGE::NAME &&
         !ZOOM::GET::spaced() && trial().document != 0;
}

auto wants(const Pull &pull) -> Flag {
  if (!::stands() || pull.document != trial().document) return false;
  ::hand = {VIEWPORT::cell(pull.from), trial().asked.samples};
  return true;
}

void turned(const Pull &pull) {
  const Cell to = VIEWPORT::cell(pull.to);
  if (to == ::hand.last && !pull.opened) return;
  RANGE::pick(::hand.last, to, RANGE::way(pull.shift, pull.alt));
  ::hand.last = to;
}

const Flag filed = PRESS::offer(
                     {.name = RANGE::NAME,
                      .rank = PRESS::HAND,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { trial().asked.samples = ::hand.before; }}) &&
                   OUTLINE::TIP::veil([](Whole) { return ::stands(); });

}  // namespace

auto PHOTO::VIEWS::RANGE::way(Flag shift, Flag alt) -> Way {
  return alt ? TAKE : shift ? ADD : NEW;
}

void PHOTO::VIEWS::RANGE::pick(Cell from, Cell to, Way way) {
  const PICTURE::Picture &picture =
    SESSION::DOCUMENTS::GET::picture(trial().document);
  const auto read = ::once(COMPOSITE::reader(picture, true));
  auto &[samples, fuzziness, invert] = trial().asked;
  if (!std::exchange(trial().chosen, true)) RAISED::title(TITLE);
  const Vector<Cell> cells =
    way == NEW ? Vector<Cell>{to} : PICTURE::line(from, to);
  for (const Cell cell : cells)
    if (
      const auto colour = TOOLS::PICK::sampled(
        read, picture.size, cell, PICK::GET::choice().sample))
      samples = LIKE::joined(
        way == NEW ? LIKE::Samples{} : samples, *colour, way == TAKE,
        fuzziness);
}
