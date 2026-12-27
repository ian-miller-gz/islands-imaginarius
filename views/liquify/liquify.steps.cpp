// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LIQUIFY::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole LETTERS = 35;
constexpr std::string_view WAYS = "WRCSBOFD";

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (act().document == 0 || HEARING::GET::silent()) return HEARING::PASSED;
  for (Whole at = 0; at < ::WAYS.size(); ++at) {
    const KEYS::Row row{.chord = {.code = Whole(::WAYS[at])}};
    if (!KEYS::met(row, struck)) continue;
    LIQUIFY::take(LIQUIFY::NETS::Way(at));
    return HEARING::TAKEN;
  }
  return HEARING::PASSED;
}

void left() { static_cast<void>(LIQUIFY::apply()); }

const Flag filed =
  STEPS::offer(
    STEPS::Step{
      .name = LIQUIFY::NAME,
      .rank = STEPS::ACT,
      .escape = [] { return act().document != 0 && LIQUIFY::leave(); },
      .enter = LIQUIFY::apply,
      .stands = [] { return act().document != 0; },
      .undo = LIQUIFY::undo,
      .redo = LIQUIFY::redo,
      .redoable = [] { return !act().net.future.empty(); },
      .undoable = [] { return !act().net.past.empty(); }}) &&
  HEARING::offer(
    HEARING::Gate{.name = LIQUIFY::NAME, .rank = ::LETTERS, .hear = ::heard}) &&
  ROSTER::offer(
    ROSTER::Hearer{
      .name = LIQUIFY::NAME,
      .turned = [](STRING::Hot, STRING::Hot) { ::left(); }}) &&
  DOCUMENTS::offer(
    {.name = LIQUIFY::NAME,
     .aimed = [](Whole) { ::left(); },
     .fronted =
       [](Whole front) {
         if (front != act().document) ::left();
       },
     .closed =
       [](Whole document) {
         if (document == act().document) LIQUIFY::clear();
       }});

}  // namespace
