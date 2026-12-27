// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "mixer.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using COLOUR::Colour;
using COLOUR::Kind;
namespace MIXER = COLOUR::MIXER;

struct Seen {
  Colour now, old;
};
std::array<Seen, COLOUR::SWATCH> seen;
MIXER::Pull pulled;
Colour older;

void followed(Kind hand) {
  auto &[now, old] = ::seen[hand];
  const Colour held = COLOUR::GET::held(hand);
  const Flag windowed =
    COLOUR::GET::standing() && COLOUR::GET::subject().kind == hand;
  if (windowed && COLOUR::GET::differs())
    old = COLOUR::GET::first().colour;
  else if (held != now)
    old = now.alpha == 0 ? held : now;
  now = held;
}

auto dropped() -> Flag {
  if (!::pulled.stands || ::pulled.deaf) return false;
  const Kind hand = COLOUR::GET::aimed();
  ::pulled.deaf = true;
  COLOUR::give(hand, ::pulled.before);
  ::seen[hand] = {::pulled.before, ::older};
  return true;
}

auto stands() -> Flag { return ::pulled.stands && !::pulled.deaf; }

const Flag filed = STEPS::offer(
  STEPS::Step{
    .name = MIXER::PAGE,
    .rank = STEPS::PULL,
    .escape = ::dropped,
    .stands = ::stands});

void returned(GUI::Handle page, Kind hand) {
  if (GUI::GET::clicked(page, "mix.old"))
    COLOUR::give(hand, ::seen[hand].old);
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::MIXER::pull() -> const Pull & { return ::pulled; }

auto PHOTO::VIEWS::COLOUR::MIXER::old(Kind hand) -> Colour {
  return ::seen[hand].old;
}

void PHOTO::VIEWS::COLOUR::MIXER::read(GUI::Handle page) {
  for (const Kind hand : {FIRST, SECOND}) ::followed(hand);
  const Kind hand = GET::aimed();
  const Colour before = GET::held(hand);
  if (GUI::GET::held(page) && !::pulled.stands) {
    ::pulled = {true, false, before};
    ::older = ::seen[hand].old;
  }
  boards().read(page);
  cells().read(page);
  ::returned(page, hand);
  if (GET::held(hand) != before)
    ::seen[hand] = {
      GET::held(hand), ::pulled.stands ? ::pulled.before : before};
  if (!GUI::GET::held(page)) ::pulled.stands = false;
}
