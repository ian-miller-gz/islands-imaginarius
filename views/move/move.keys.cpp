// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot NEAR = "Nudge", FAR = "Nudge by 10";
constexpr Integer LONG = 10;

template <Integer X, Integer Y>
auto near() -> Flag {
  return MOVE::nudge({X, Y});
}

auto arrow(NATIVE::Action key, Flag shift) -> KEYS::Row {
  return {
    .area = MOVE::AREA,
    .act = shift ? ::FAR : ::NEAR,
    .chord = {.action = key, .shift = shift},
    .repeats = true};
}

template <Integer X, Integer Y>
auto offered(NATIVE::Action key) -> Flag {
  return HEARING::offer(Act{::arrow(key, false), ::near<X, Y>}) &&
         HEARING::offer(Act{::arrow(key, true), ::near<X* ::LONG, Y* ::LONG>});
}

const Flag filed =
  ::offered<-1, 0>(NATIVE::LEFT) && ::offered<1, 0>(NATIVE::RIGHT) &&
  ::offered<0, -1>(NATIVE::UP) && ::offered<0, 1>(NATIVE::DOWN);

}  // namespace
