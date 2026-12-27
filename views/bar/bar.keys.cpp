// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/dialog.hpp>

#include "bar.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::BAR;
using BAR::Word;
namespace NATIVE = INPUT::KEYS;

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (*MENU::GET::standing() == '\0') return HEARING::PASSED;
  if (struck.action == NATIVE::LEFT || struck.action == NATIVE::RIGHT)
    BAR::step(struck.action == NATIVE::RIGHT);
  return HEARING::TAKEN;
}

auto ours() -> Flag {
  if (HEARING::GET::given() || GUI::DIALOG::GET::active()) return false;
  if (*MENU::GET::standing() != '\0') return true;
  return !FACE::GET::standing() && *RAISED::GET::standing() == '\0' &&
         *QUESTION::GET::standing() == '\0';
}

void lettered(Whole letter) {
  if (!::ours()) return;
  for (const Word &word : WORDS)
    if (Whole(word.letter) == letter && shown(word)) {
      BAR::raise(word.menu);
      return MENU::light();
    }
}

auto offered() -> Flag {
  HEARING::lettered(::lettered);
  return HEARING::offer(
    HEARING::Gate{.name = "bar", .rank = HEARING::MENU + 1, .hear = ::heard});
}

const Flag filed = ::offered();

}  // namespace
