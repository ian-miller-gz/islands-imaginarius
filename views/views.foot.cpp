// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.foot.hpp"

#include <string>
#include <string_view>

#include "../text.hpp"
#include "../work.hpp"
#include "views.foot.internal.hpp"
#include "views.frame.hpp"
#include "views.refused.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot CLEAR = "foot.clear";
constexpr Float STAYS = 6.0f;
constexpr Whole LAST = 1000;

FOOT::Said said;
Float age = 0.0f;

void acting() {
  const STRING::Hot id = WORK::ACTS::GET::note();
  static Flag ours = false;
  const Flag stands = !std::string_view(id).empty();
  const Whole percent = Whole(WORK::ACTS::GET::done() * 100);
  if (stands) FOOT::note(FOOT::WORKING, id, {std::to_string(percent)});
  if (!stands && ours) FOOT::lower(FOOT::WORKING);
  ours = stands;
}

void aged() {
  ::age += VIEWS::GET::seconds();
  if (::age > ::STAYS) FOOT::lower(FOOT::TOLD);
}

void turned() {
  ::acting();
  ::aged();
  FOOT::lay(::said);
  for (String &reading : ::said.readings) reading.clear();
}

const Flag filed = VIEWS::offer(
  Turn{.name = "foot", .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::FOOT::say(Reading reading, const String &text) {
  ::said.readings[reading] = text;
}

auto PHOTO::VIEWS::FOOT::written(PALETTE::Colour colour) -> String {
  if (colour.alpha == 0) return PHOTO::TEXT::get(::CLEAR);
  return "#" + PALETTE::HEX::written(colour, colour.alpha != PALETTE::WHOLE);
}

void PHOTO::VIEWS::FOOT::note(
  Rank rank, const String &id, const Vector<String> &parts) {
  if (rank == TOLD) ::age = 0.0f;
  ::said.notes[rank] = PHOTO::TEXT::fill(id, parts);
  if (rank != TOLD) return;
  ::said.refused = REFUSED::suits(id);
  if (::said.refused) REFUSED::raise(id, ::said.notes[TOLD]);
}

void PHOTO::VIEWS::FOOT::lower(Rank rank) { ::said.notes[rank].clear(); }

auto PHOTO::VIEWS::FOOT::GET::note() -> const String & {
  for (Whole rank = RANKS - 1; rank > TOLD; --rank)
    if (!::said.notes[rank].empty()) return ::said.notes[rank];
  return ::said.notes[TOLD];
}
