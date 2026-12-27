// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include <island/graphics/text/text.hpp>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.marks.hpp"
#include "layers.order.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;
using SURFACE::Rectangle;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Float NORTH = 2.0f, SQUARE = 4.0f;
constexpr Float FAINT = 0.4f;

void resized(Whole document) {
  for (Slot &slot : store().slots)
    if (slot.document == document) slot.stale = true;
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.before.size != told.edit.after.size)
    return ::resized(told.document);
  for (const auto &[layer, tiles, face] : told.touched)
    if (const Whole at = found(told.document, layer, face); at != NONE)
      store().slots[at].owed.insert(tiles.begin(), tiles.end());
}

void closed(Whole document) {
  for (Slot &slot : store().slots)
    if (slot.document == document) slot = {};
}

auto listed(GUI::Handle page) -> ROOM::Box {
  const ROOM::Box panel = DOCK::GET::room(LAYERS::PAGE);
  const GUI::Position at = GUI::GET::position(page, LAYERS::LIST);
  const GUI::Extent size = GUI::GET::measured(page, LAYERS::LIST);
  return {panel.x + at.x, panel.y + at.y, size.w, size.h};
}

void laid(
  const Slot &slot, Whole at, const Rectangle &room, const Rectangle &crop,
  GFX::Pass &pass) {
  const auto [w, h] = COMPOSITE::THUMB::fit(slot.size, store().side);
  const PICTURE::Cell from = corner(at);
  const Float side = Float(store().side);
  PLATE::lay(
    store().plate,
    {.from = {Float(from.x), Float(from.y), Float(w), Float(h)},
     .to =
       {room.x + std::floor((side - Float(w)) / 2),
        room.y + std::floor((side - Float(h)) / 2), Float(w), Float(h)},
     .crop = crop,
     .strength = LAYERS::lifted(slot.layer) ? ::FAINT : 1.0f,
     .square = std::round(::SQUARE * GFX::TEXT::GET::scale())},
    pass);
}

const Flag filed = DOCUMENTS::offer(
  {.name = "layers.thumbs", .told = ::told, .closed = ::closed});

}  // namespace

void PHOTO::VIEWS::LAYERS::thumbed(GFX::Pass &pass) {
  const GUI::Handle page = GET::page();
  const ROOM::Box list = ::listed(page);
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) tinted(pass, list);
  const Float step = GUI::GET::pitch(page, LIST) + GUI::GET::pad(page, LIST);
  Float down = list.y + ::NORTH;
  const auto put = [&](Whole at, Float x) {
    if (at == NONE) return;
    const Rectangle room = THUMBS::squared(
      ROOM::placed({list.x + x, down, THUMBS::SIDE, THUMBS::SIDE}));
    ::laid(
      store().slots[at], at, room, THUMBS::squared(ROOM::placed(list)), pass);
  };
  for (const PICTURE::TREE::Line &line : showing()) {
    const PICTURE::Layer &layer = PICTURE::layer(LAYERS::shown(), line.layer);
    const Seats at = seats(layer, line.depth);
    if (pictured(layer)) put(found(front, line.layer, PICTURE::BODY), at.thumb);
    if (layer.mask) put(found(front, line.layer, PICTURE::MASK), at.mask);
    down += step;
  }
}
