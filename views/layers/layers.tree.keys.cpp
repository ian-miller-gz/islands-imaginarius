// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

auto lettered(STRING::Hot act, Char letter, Flag shift) -> KEYS::Row {
  return {
    .area = LAYERS::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

const KEYS::Row CLEAR = {
  .area = LAYERS::AREA, .act = LAYERS::CLEARS, .chord = {.code = '/'}};

const KEYS::Row CLIPPED = {
  .area = LAYERS::AREA,
  .act = LAYERS::CLIPS,
  .chord = {.code = 'G', .control = true, .alt = true}};

const Act ACTS[] = {
  {::lettered(LAYERS::GATHERS, 'G', false), ::acted<LAYERS::gather>, true},
  {::lettered(LAYERS::PARTS, 'G', true), ::acted<LAYERS::ungroup>, true},
  {::CLIPPED, ::acted<LAYERS::clip>, true},
  {::lettered(LAYERS::CLIPS, 'M', true), ::acted<LAYERS::clip>, true},
  {::CLEAR, ::acted<LAYERS::clear>, true}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
