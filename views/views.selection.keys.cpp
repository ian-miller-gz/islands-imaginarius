// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.hearing.hpp"
#include "views.selection.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot AREA = "Select", INVERSE = "Inverse";
constexpr Whole SEVENTH = 7;

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

auto row(STRING::Hot act, Char letter, Flag shift = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

constexpr KEYS::Row INVERTED = {
  .area = ::AREA,
  .act = ::INVERSE,
  .chord = {
    .action = INPUT::KEYS::HOTKEY, .code = ::SEVENTH, .shift = true}};

const Flag filed =
  HEARING::offer(Act{::row("All", 'A'), ::acted<SELECTION::all>, true}) &&
  HEARING::offer(Act{::row("Deselect", 'D'), ::acted<SELECTION::none>, true}) &&
  HEARING::offer(
    Act{::row("Reselect", 'D', true), ::acted<SELECTION::last>, true}) &&
  HEARING::offer(
    Act{::row(::INVERSE, 'I', true), ::acted<SELECTION::rest>, true}) &&
  HEARING::offer(Act{::INVERTED, ::acted<SELECTION::rest>, true});

}  // namespace
