// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 20;
constexpr Whole SHOWN = 110;
constexpr Char DOT = '.';

void turned() {
  VIEWS::PALETTE::presses();
  VIEWS::PALETTE::buttons();
  VIEWS::PALETTE::files();
}

void written() {
  VIEWS::PALETTE::rows();
  VIEWS::PALETTE::dress();
}

auto taken(Whole rank, void (*turn)()) -> Turn {
  return {
    .name = VIEWS::PALETTE::PAGE, .stage = TURN, .rank = rank, .turn = turn};
}

const Flag filed = VIEWS::offer(::taken(::RANK, ::turned)) &&
                   VIEWS::offer(::taken(::SHOWN, ::written)) &&
                   FACE::offer(
                     FACE::Page{
                       .name = VIEWS::PALETTE::PAGE,
                       .layout = VIEWS::PALETTE::PAGE,
                       .rank = FACE::PANEL,
                       .panel = "swatches.panel",
                       .seat = DOCK::GET::seat}) &&
                   DOCK::offer(
                     DOCK::Panel{
                       .name = "swatches",
                       .page = VIEWS::PALETTE::PAGE,
                       .title = "dock.swatches",
                       .group = DOCK::COLOUR,
                       .rank = 1});

}  // namespace

auto PHOTO::VIEWS::PALETTE::shown() -> const PHOTO::PALETTE::Palette & {
  return DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).palette;
}

auto PHOTO::VIEWS::PALETTE::part(GUI::Handle page, const String &id) -> Whole {
  const String head = String(LIST) + ::DOT;
  const Whole dot = id.find(CELL, head.size());
  if (!id.starts_with(head) || dot == String::npos) return NONE;
  const Whole row =
    STRING::number<Whole>(id.substr(head.size(), dot - head.size()), NONE);
  const Whole cell =
    STRING::number<Whole>(id.substr(dot + String(CELL).size()), NONE);
  if (row == NONE || cell == NONE) return NONE;
  const Whole at =
    (GUI::GET::first(page, LIST) + row) * PHOTO::PALETTE::ACROSS + cell;
  return at < shown().swatches.size() ? at : NONE;
}

void PHOTO::VIEWS::PALETTE::choose(Whole document, Whole swatch, Place hand) {
  const auto &swatches = DOCUMENTS::GET::picture(document).palette.swatches;
  if (swatch >= swatches.size()) return;
  const auto colour = PHOTO::PALETTE::colour(swatches[swatch]);
  aim(document, swatch, hand);
  if (hand == SECOND) return SESSION::COLOURS::second(colour);
  SESSION::COLOURS::first(colour);
  reveal(document, swatch);
}
