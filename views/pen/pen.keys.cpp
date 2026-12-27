// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/input.hpp>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PEN::act;
namespace NATIVE = INPUT::KEYS;

constexpr double LONG = 10;

auto listens() -> Flag {
  return *PEN::hand() != '\0' && act().document != 0 &&
         *RAISED::GET::standing() == '\0' && *MENU::GET::standing() == '\0' &&
         *QUESTION::GET::standing() == '\0' &&
         !FACE::GET::standing() && !HEARING::GET::given();
}

auto nudged(const PHOTO::KEYS::Chord &struck) -> HEARING::Answer {
  if (act().hand.chosen.empty() || PEN::grows() || act().due)
    return HEARING::PASSED;
  const double by = struck.shift ? ::LONG : 1;
  PATH::Point way;
  if (struck.action == NATIVE::LEFT) way.x = -by;
  if (struck.action == NATIVE::RIGHT) way.x = by;
  if (struck.action == NATIVE::UP) way.y = -by;
  if (struck.action == NATIVE::DOWN) way.y = by;
  PEN::Hand &hand = act().hand;
  hand.held.reset();
  hand.path = TOOLS::DIRECT::moved(hand, way, false);
  PEN::change("act.points");
  return HEARING::TAKEN;
}

auto heard(const PHOTO::KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (struck.control || struck.alt || !::listens()) return HEARING::PASSED;
  const Flag arrow =
    struck.action >= NATIVE::LEFT && struck.action <= NATIVE::DOWN;
  if (arrow) return ::nudged(struck);
  const Flag removes =
    struck.action == NATIVE::ERASE || struck.action == NATIVE::DELETE;
  return removes && PEN::remove() ? HEARING::TAKEN : HEARING::PASSED;
}

const Flag filed = HEARING::offer(
  HEARING::Gate{
    .name = PEN::NAME, .rank = HEARING::REGIONS, .hear = ::heard});

}  // namespace
