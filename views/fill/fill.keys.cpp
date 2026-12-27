// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
using PHOTO::PALETTE::Colour;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HANDS = SESSION::COLOURS::GET;

constexpr STRING::Hot AREA = "Paint", OPEN = "Fill";
constexpr Whole RANK = 210, FIFTH = 5;

template <auto (*COLOUR)()->Colour, Flag KEEP>
auto laid() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) FILL::lay(front, {.colour = COLOUR(), .keep = KEEP});
  return front != 0;
}

auto row(STRING::Hot act, Flag alt, Flag shift) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {
      .action = INPUT::KEYS::DELETE,
      .control = !alt,
      .shift = shift,
      .alt = alt}};
}

auto able() -> Flag { return DOCUMENTS::GET::front() != 0; }

auto keyed() -> Flag {
  if (::able()) FILL::raise();
  return ::able();
}

constexpr STRING::Hot FIRST = "Fill foreground", SECOND = "Fill background";
constexpr STRING::Hot FIRSTKEPT = "Fill foreground kept";
constexpr STRING::Hot SECONDKEPT = "Fill background kept";

const Flag filed =
  HEARING::offer(
    Act{::row(::FIRST, true, false), ::laid<HANDS::first, false>, true}) &&
  HEARING::offer(
    Act{::row(::SECOND, false, false), ::laid<HANDS::second, false>, true}) &&
  HEARING::offer(
    Act{::row(::FIRSTKEPT, true, true), ::laid<HANDS::first, true>, true}) &&
  HEARING::offer(
    Act{::row(::SECONDKEPT, false, true), ::laid<HANDS::second, true>, true}) &&
  HEARING::offer(
    Act{
      {.area = "Edit",
       .act = ::OPEN,
       .chord =
         {.action = INPUT::KEYS::HOTKEY, .code = ::FIFTH, .shift = true}},
      ::keyed,
      true}) &&
  MENU::offer(
    {.menu = "edit",
     .id = "edit.fill",
     .rank = ::RANK,
     .act = FILL::raise,
     .able = ::able,
     .key = ::OPEN});

}  // namespace
