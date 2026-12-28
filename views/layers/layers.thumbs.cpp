// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/graphics/text/text.hpp>

#include "../../session.hpp"
#include "layers.marks.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHARE = 64;

void opened() {
  Store &now = store();
  const Whole side =
    Whole(std::llround(LAYERS::THUMBS::SIDE * GFX::TEXT::GET::scale()));
  if (now.plate == 0) now.plate = PLATE::create({WIDE, WIDE});
  if (now.side == side || side == 0) return;
  now.side = side;
  now.slots.assign((WIDE / side) * (WIDE / side), {});
}

auto turned(const Row &row, PICTURE::Face face, Whole most) -> Whole {
  Slot &slot = seated(row, face);
  most -= std::min(make(slot, row.layer, most), most);
  if (slot.written) return most;
  const Whole at = Whole(&slot - store().slots.data());
  PLATE::write(
    store().plate, corner(at), {store().side, store().side}, slot.cell);
  slot.written = true;
  return most;
}

}  // namespace

void PHOTO::VIEWS::LAYERS::thumbs() {
  const Whole document = DOCUMENTS::GET::front();
  ::opened();
  ++store().turn;
  if (document == 0 || *PRESS::GET::taker() != '\0') return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Picture &tried = shown();
  Whole left = ::SHARE;
  for (const PICTURE::TREE::Line &line : showing()) {
    const Whole at = PICTURE::place(tried, line.layer);
    if (at == NONE) continue;
    const Flag laid = PICTURE::place(picture, line.layer) != NONE;
    const PICTURE::Layer &layer = tried.layers[at];
    const PICTURE::Layer &own =
      laid ? PICTURE::layer(picture, line.layer) : layer;
    if (pictured(layer))
      left = ::turned(
        {document, plain(layer, PICTURE::BODY) ? layer : own, laid},
        PICTURE::BODY, left);
    if (own.mask) left = ::turned({document, own, laid}, PICTURE::MASK, left);
  }
}
