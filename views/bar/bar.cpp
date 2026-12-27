// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <iterator>

#include "../../text.hpp"
#include "bar.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::BAR;
using BAR::Word;

constexpr Whole LAST = 910;
constexpr Float SIZE = 14.0f, PAD = 8.0f, LEAST = 4.0f, DEEP = 28.0f;

auto written(const Word &word) -> Float {
  return std::ceil(ROOM::wide(PHOTO::TEXT::get(word.button), ::SIZE));
}

auto padded(Float room) -> Float {
  Float wide = 0.0f, count = 0.0f;
  for (const Word &word : WORDS) {
    if (!shown(word)) continue;
    wide += ::written(word);
    count += 1.0f;
  }
  const Float pad = (room - wide) / (2.0f * std::max(count, 1.0f));
  return std::clamp(pad, ::LEAST, ::PAD);
}

struct Row {
  Float room = 0.0f, pad = 0.0f, x = 0.0f;
};
constexpr Float NEAR = 0.01f;

auto laid(GUI::Handle page, const Word &word, const ::Row &row, Flag lit)
  -> Float {
  const Float x = row.x, wide = ::written(word) + 2 * row.pad;
  const Flag stands = shown(word) && x + wide <= row.room + ::NEAR;
  GUI::set(page, word.button, GUI::Visibility{stands});
  if (!stands) return 0.0f;
  GUI::set(page, word.button, GUI::Position{x, 0.0f});
  GUI::set(page, word.button, GUI::Extent{wide, ::DEEP});
  GUI::set(page, word.button, GUI::Style{lit ? "mark" : "entry"});
  return wide;
}

void turned() {
  const GUI::Handle page = FACE::GET::page(PAGE);
  const Float room = ROOM::GET::plan().words.w;
  const Whole lit = raised();
  ::Row row = {.room = room, .pad = ::padded(room)};
  for (Whole word = 0; word < std::size(WORDS); ++word)
    row.x += ::laid(page, WORDS[word], row, word == lit);
}

const Flag filed = VIEWS::offer(
  Turn{.name = "bar.words", .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::BAR::shown(const Word &word) -> Flag {
  return MENU::GET::stocked(word.menu);
}

auto PHOTO::VIEWS::BAR::raised() -> Whole {
  const RAISED::Control &by = MENU::GET::raiser();
  for (Whole word = 0; word < std::size(WORDS); ++word)
    if (
      std::string_view(by.id) == WORDS[word].button &&
      std::string_view(MENU::GET::standing()) == WORDS[word].menu)
      return word;
  return NONE;
}

void PHOTO::VIEWS::BAR::raise(STRING::Hot menu) {
  const RAISED::Control word = at(menu);
  for (const Word &one : WORDS) {
    if (std::string_view(one.button) != word.id) continue;
    if (std::string_view(MENU::GET::standing()) != one.menu)
      MENU::raise(one.menu, word);
    if (std::string_view(one.menu) != menu) MENU::beside(menu);
  }
}

void PHOTO::VIEWS::BAR::step(Flag east) {
  const Whole count = std::size(WORDS);
  Whole word = raised();
  if (word == NONE) return;
  do word = (word + (east ? 1 : count - 1)) % count;
  while (!shown(WORDS[word]));
  MENU::raise(WORDS[word].menu, at(WORDS[word].menu));
  MENU::light();
}
