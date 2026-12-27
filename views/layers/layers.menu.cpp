// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole FIRST = 10, MASKED = 110, STYLED = 120;

struct Asked {
  Whole document = 0, layer = 0;
};
Asked asked;

auto able() -> Flag { return PIECE::GET::idle(::asked.document); }

void renamed() { LAYERS::rename(::asked.document, ::asked.layer); }

const Flag filed = MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "layer.rename",
                      .rank = ::FIRST,
                      .act = ::renamed,
                      .able = ::able,
                      .key = "Rename"}) &&
                   MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "leads.layer.mask",
                      .rank = ::MASKED,
                      .leads = LAYERS::MASK::MENU}) &&
                   MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "leads.layer.style",
                      .rank = ::STYLED,
                      .leads = STYLE::MENU});

}  // namespace

void PHOTO::VIEWS::LAYERS::menus() {
  const GUI::Handle page = GET::page();
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (!ask.asked) return;
  const auto [place, cell] = part(page, String(ask.target));
  if (place == NONE) return;
  const Whole layer = LAYERS::layer(GUI::GET::first(page, LIST) + place);
  if (layer == 0) return;
  ::asked = {DOCUMENTS::GET::front(), layer};
  if (cell == VEIL && shown().aimed != layer)
    choose(::asked.document, layer, {}, PICTURE::MASK);
  if (cell == VEIL)
    return MENU::raise(MASK::MENU, {PAGE, GET::seat(place).c_str()});
  if (!picked(shown(), layer)) aim(::asked.document, layer);
  MENU::raise(ROW, {PAGE, GET::seat(place).c_str()});
}
