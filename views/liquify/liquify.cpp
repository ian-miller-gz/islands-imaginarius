// SPDX-License-Identifier: AGPL-3.0-or-later
#include "liquify.hpp"

#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LIQUIFY::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 120;

void opened() {
  const TRIAL::Answer answer = TRIAL::open(act().document, LIQUIFY::NAME);
  if (answer == TRIAL::REFUSED) return LIQUIFY::clear();
  if (answer == TRIAL::WAIT) return;
  act().opened = true;
  act().net.mesh = LIQUIFY::NETS::mesh(TRIAL::GET::before().size);
}

auto ours() -> Flag {
  return TRIAL::GET::standing() &&
         std::string_view(TRIAL::GET::whose()) == LIQUIFY::NAME;
}

void turned() {
  if (act().document == 0) return;
  if (!act().opened) return ::opened();
  if (!::ours()) return LIQUIFY::clear();
  LIQUIFY::show();
  LIQUIFY::answered();
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = LIQUIFY::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::LIQUIFY::act() -> Act & {
  static Act one;
  return one;
}

void PHOTO::VIEWS::LIQUIFY::raise(Whole document) {
  if (!DOCUMENTS::GET::stands(document) || act().document == document) return;
  static_cast<void>(apply());
  act() = {.document = document};
  ROSTER::lend(&options());
  ::opened();
}

void PHOTO::VIEWS::LIQUIFY::clear() {
  act() = {};
  ROSTER::lend(nullptr);
}

void PHOTO::VIEWS::LIQUIFY::restore() {
  if (GET::standing()) static_cast<void>(NETS::restore(act().net));
}

auto PHOTO::VIEWS::LIQUIFY::undo() -> Flag {
  if (GET::standing()) static_cast<void>(NETS::undo(act().net));
  return act().document != 0;
}

auto PHOTO::VIEWS::LIQUIFY::redo() -> Flag {
  if (GET::standing()) static_cast<void>(NETS::redo(act().net));
  return act().document != 0;
}

auto PHOTO::VIEWS::LIQUIFY::GET::standing() -> Flag { return act().opened; }

auto PHOTO::VIEWS::LIQUIFY::GET::net() -> const NETS::Act & {
  return act().net;
}
