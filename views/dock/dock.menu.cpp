// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <utility>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using HEARING::Act;
using MENU::Row;

constexpr STRING::Hot MENU = "window", AREA = "Panels";
constexpr Whole PITCH = 10;
constexpr Whole COLOUR = 6, LAYERS = 7;

auto names() -> std::array<STRING::Hot, DOCK::ALL> & {
  static std::array<STRING::Hot, DOCK::ALL> names{};
  return names;
}

template <Whole PLACE>
void toggled() {
  static_cast<void>(DOCK::toggle(::names()[PLACE]));
}

template <Whole PLACE>
auto ticked() -> Flag {
  return DOCK::GET::shown(::names()[PLACE]);
}

struct Pair {
  void (*act)() = nullptr;
  auto (*ticked)() -> Flag = nullptr;
};

template <Whole... PLACES>
constexpr auto paired(std::integer_sequence<Whole, PLACES...>)
  -> std::array<Pair, sizeof...(PLACES)> {
  return {Pair{::toggled<PLACES>, ::ticked<PLACES>}...};
}
constexpr auto PAIRS =
  ::paired(std::make_integer_sequence<Whole, DOCK::ALL>{});

template <Whole GROUP>
auto heard() -> Flag {
  const Vector<DOCK::Panel> some = DOCK::panels(GROUP);
  return !some.empty() && DOCK::toggle(some.front().name);
}

auto keyed(STRING::Hot act, Whole number, auto (*heard)()->Flag) -> Act {
  return {
    {.area = ::AREA,
     .act = act,
     .chord = {.action = INPUT::KEYS::HOTKEY, .code = number}},
    heard};
}

const Flag filed =
  HEARING::offer(::keyed("Colour", ::COLOUR, ::heard<DOCK::COLOUR>)) &&
  HEARING::offer(::keyed("Layers", ::LAYERS, ::heard<DOCK::LAYERS>));

}  // namespace

void PHOTO::VIEWS::DOCK::list(const Panel &panel, Whole place) {
  if (place >= ALL) return;
  ::names()[place] = panel.name;
  MENU::offer(
    Row{
      .menu = ::MENU,
      .id = panel.title,
      .rank = Whole(panel.group) * ::PITCH + panel.rank,
      .act = ::PAIRS[place].act,
      .ticked = ::PAIRS[place].ticked,
      .key = panel.key});
}
