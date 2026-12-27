// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "palette.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
using PHOTO::PALETTE::Colour;
namespace SWATCHES = PHOTO::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace COLOURS = SESSION::COLOURS;

constexpr STRING::Hot AREA = "Tools";
constexpr Colour BLACK = {.alpha = SWATCHES::WHOLE};
constexpr Colour WHITE = {
  SWATCHES::WHOLE, SWATCHES::WHOLE, SWATCHES::WHOLE, SWATCHES::WHOLE};

auto swapped() -> Flag {
  COLOURS::swap();
  return true;
}

auto reset() -> Flag {
  COLOURS::first(::BLACK);
  COLOURS::second(::WHITE);
  return true;
}

auto followed(Colour hand, const SWATCHES::Turned &turned) -> Colour {
  const Colour opaque = {hand.red, hand.green, hand.blue, SWATCHES::WHOLE};
  if (opaque != turned.from) return hand;
  return {turned.to.red, turned.to.green, turned.to.blue, hand.alpha};
}

void told(const DOCUMENTS::Told &told) {
  const auto &[document, way, edit, touched] = told;
  const Flag back = way == DOCUMENTS::UNDONE;
  const SWATCHES::Turned turned = SWATCHES::turned(
    back ? edit.after.palette : edit.before.palette,
    back ? edit.before.palette : edit.after.palette);
  if (!turned.any) return;
  COLOURS::first(::followed(COLOURS::GET::first(), turned));
  COLOURS::second(::followed(COLOURS::GET::second(), turned));
}

auto row(STRING::Hot act, Char sign) -> KEYS::Row {
  return {.area = ::AREA, .act = act, .chord = {.code = Whole(sign)}};
}

const Act ACTS[] = {
  {::row("Swap colours", 'X'), ::swapped},
  {::row("Default colours", 'D'), ::reset}};

const Flag filed =
  std::ranges::all_of(
    ::ACTS, [](const Act &act) { return HEARING::offer(act); }) &&
  DOCUMENTS::offer({.name = "palette.hands", .told = ::told});

}  // namespace
