// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.copies.hpp"
#include "layers.lines.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace NATIVE = INPUT::KEYS;

constexpr Whole RENAME = 2;

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

template <Integer UP>
void chosen(Whole document) {
  const Whole at = LAYERS::line(DOCUMENTS::GET::picture(document).aimed);
  const Whole next = LAYERS::layer(at - Whole(UP));
  if (at != NONE && next != 0) LAYERS::aim(document, next);
}

void renamed(Whole document) {
  LAYERS::rename(document, DOCUMENTS::GET::picture(document).aimed);
}

auto lettered(STRING::Hot act, Char letter, Flag shift = true) -> KEYS::Row {
  return {
    .area = LAYERS::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

auto paged(STRING::Hot act, NATIVE::Action action) -> KEYS::Row {
  return {
    .area = LAYERS::AREA,
    .act = act,
    .chord = {.action = action},
    .repeats = true};
}

const KEYS::Row STAMPED = {
  .area = LAYERS::AREA,
  .act = LAYERS::STAMPS,
  .chord = {.code = 'E', .control = true, .shift = true, .alt = true}};

const KEYS::Row NAMED = {
  .area = LAYERS::AREA,
  .act = "Rename",
  .chord = {.action = NATIVE::HOTKEY, .code = ::RENAME}};

const Act ACTS[] = {
  {::lettered("New layer", 'N'), ::acted<LAYERS::add>, true},
  {::lettered(LAYERS::VIA_COPY, 'J', false), ::acted<LAYERS::copied>, true},
  {::lettered(LAYERS::VIA_CUT, 'J'), ::acted<LAYERS::cut>, true},
  {::lettered(LAYERS::MERGE, 'E', false), ::acted<LAYERS::merge>, true},
  {::lettered(LAYERS::VISIBLE, 'E'), ::acted<LAYERS::visible>, true},
  {::STAMPED, ::acted<LAYERS::stamp>, true},
  {::NAMED, ::acted<::renamed>, true},
  {::paged("Layer above", NATIVE::PRIOR), ::acted<::chosen<1>>},
  {::paged("Layer below", NATIVE::NEXT), ::acted<::chosen<-1>>}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
