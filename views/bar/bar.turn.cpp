// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "bar.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::BAR;
using BAR::Word;

constexpr Float SOON = 0.3f;

Float since = SOON;

auto word(std::string_view id) -> const Word * {
  const auto *at = std::ranges::find_if(
    WORDS, [&](const Word &one) { return id == one.button; });
  return at == std::end(WORDS) ? nullptr : at;
}

auto told(GUI::Handle page, GUI::Event::Kind kind) -> const Word * {
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == kind)
      if (const Word *found = ::word(String(event.id))) return found;
  return nullptr;
}

void raised(const Word &one) { MENU::raise(one.menu, at(one.menu)); }

void turned() {
  const GUI::Handle page = FACE::GET::page(PAGE);
  ::since = std::min(::since + VIEWS::GET::seconds(), ::SOON);
  if (FACE::GET::over() != page) return;
  const Whole stands = BAR::raised();
  if (const Word *one = ::told(page, GUI::Event::PRESSED)) {
    const Flag same = stands != NONE && one == &WORDS[stands];
    if (!same || ::since >= ::SOON) ::raised(*one);
    return;
  }
  const Word *one = ::told(page, GUI::Event::ENTERED);
  if (stands == NONE || one == nullptr || one == &WORDS[stands]) return;
  ::raised(*one);
  ::since = 0.0f;
}

const Flag filed =
  VIEWS::offer(Turn{.name = "bar", .stage = TURN, .turn = ::turned});

}  // namespace
