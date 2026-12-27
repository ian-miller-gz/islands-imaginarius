// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"
#include "../views.discard.hpp"
#include "clip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;

constexpr STRING::Hot AREA = "Edit";

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

auto gone() -> Flag {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  const PICTURE::Picture &picture = SESSION::DOCUMENTS::GET::picture(front);
  if (front == 0 || picture.selection || picture.piece)
    return ::acted<CLIP::clear>();
  LAYERS::discard(front);
  return true;
}

auto row(STRING::Hot act, Char letter, Flag shift = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

const KEYS::Row GONE = {
  .area = ::AREA,
  .act = CLIP::DELETE,
  .chord = {.action = INPUT::KEYS::DELETE}};

const Flag filed =
  HEARING::offer(Act{::row(CLIP::CUT, 'X'), ::acted<CLIP::cut>, true}) &&
  HEARING::offer(Act{::row(CLIP::COPY, 'C'), ::acted<CLIP::copy>, true}) &&
  HEARING::offer(
    Act{::row(CLIP::VISIBLE, 'C', true), ::acted<CLIP::visible>, true}) &&
  HEARING::offer(Act{::row(CLIP::PASTE, 'V'), ::acted<CLIP::paste>, true}) &&
  HEARING::offer(
    Act{::row(CLIP::HOME, 'V', true), ::acted<CLIP::home>, true}) &&
  HEARING::offer(Act{::GONE, ::gone, true});

}  // namespace
