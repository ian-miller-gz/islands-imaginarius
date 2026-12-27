// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.hearing.hpp"
#include "split.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
using SPLIT::LOWER;
using SPLIT::UPPER;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot AREA = "View";
constexpr Whole OPEN = 3, CROSS = 4, TAKE = 8;

template <void (*ACT)()>
auto acted() -> Flag {
  ACT();
  return true;
}

void toggled() { SPLIT::open(!SPLIT::GET::opened()); }

void crossed() { SPLIT::focus(SPLIT::GET::focus() == UPPER ? LOWER : UPPER); }

auto row(STRING::Hot act, const KEYS::Chord &chord) -> KEYS::Row {
  return {.area = ::AREA, .act = act, .chord = chord};
}

const Act ACTS[] = {
  {::row("Second view", {.action = NATIVE::HOTKEY, .code = ::OPEN}),
   ::acted<::toggled>},
  {::row("Other view", {.action = NATIVE::HOTKEY, .code = ::CROSS}),
   ::acted<::crossed>},
  {::row("Divider", {.action = NATIVE::HOTKEY, .code = ::TAKE}),
   ::acted<SPLIT::grip>}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
