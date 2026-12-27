// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.stack.mask.hpp"

#include <utility>

#include "../cartridge.hpp"
#include "picture.beyond.hpp"
#include "picture.stack.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using STACK::Veil;

auto even(Size size, Channel value) -> Selection {
  return std::make_shared<const Cover>(Cover{size, value, nullptr});
}

auto made(const Picture &picture, Veil veil) -> Selection {
  if (veil == STACK::REVEAL) return ::even(picture.size, PALETTE::WHOLE);
  if (veil == STACK::HIDE) return ::even(picture.size, 0);
  if (veil == STACK::CHOSEN) return picture.selection;
  return std::make_shared<const Cover>(rest(*picture.selection));
}

auto thinned(const Layer &layer) -> std::shared_ptr<const Beyond> {
  if (!layer.beyond) return nullptr;
  const Window all = BEYOND::window(layer);
  Layer wide = BEYOND::wide(layer, all);
  Vector<Patch> patches;
  for (Whole tile = 0; tile < tiles(wide.tiles.size); ++tile)
    if (const Tile &old = at(wide.tiles, tile))
      patches.push_back(
        {tile,
         PICTURE::thinned(old, shade(*wide.mask, tile), layer.facts.density)});
  wide.tiles = with(wide.tiles, patches);
  wide.mask = nullptr;
  return BEYOND::narrow(std::move(wide), all, layer.tiles.size).beyond;
}

auto selects(Veil veil) -> Flag {
  return veil == STACK::CHOSEN || veil == STACK::REST;
}

}  // namespace

auto PHOTO::PICTURE::STACK::veils(
  const Picture &picture, Whole layer, Veil veil) -> Flag {
  const Whole found = place(picture, layer);
  if (found == NONE) return false;
  const Layer &held = picture.layers[found];
  if (held.mask || held.facts.locked) return false;
  return !::selects(veil) || picture.selection;
}

auto PHOTO::PICTURE::STACK::veiled(
  const Picture &picture, Whole layer, Veil veil) -> Edit {
  if (!veils(picture, layer, veil)) return edit(STACKED, picture, picture);
  Picture after = masked(picture, layer, ::made(picture, veil)).after;
  if (::selects(veil)) after.selection = nullptr;
  return edit(STACKED, picture, std::move(after), ACT::MASK);
}

auto PHOTO::PICTURE::STACK::applies(const Picture &picture, Whole layer)
  -> Flag {
  const Whole found = place(picture, layer);
  if (found == NONE) return false;
  const Layer &held = picture.layers[found];
  const Facts &facts = held.facts;
  return held.form == PIXEL && held.mask && !facts.locked && !facts.paint &&
         !facts.clear;
}

auto PHOTO::PICTURE::STACK::turn(Applied &applied, Whole tiles) -> Flag {
  const Layer &held = PICTURE::layer(applied.before, applied.layer);
  const Whole all = PICTURE::tiles(held.tiles.size);
  if (!held.mask || !held.tiles.table) return true;
  for (; tiles > 0 && applied.next < all; ++applied.next) {
    const Tile &old = at(held.tiles, applied.next);
    if (!old) continue;
    const Shade mask = shade(*held.mask, applied.next);
    Tile thin = thinned(old, mask, held.facts.density);
    if (thin != old) applied.patches.push_back({applied.next, std::move(thin)});
    --tiles;
  }
  return applied.next == all;
}

auto PHOTO::PICTURE::STACK::done(const Applied &applied) -> Edit {
  Picture after = applied.before;
  if (!applies(after, applied.layer)) return edit(STACKED, after, after);
  Layer &held = after.layers[place(after, applied.layer)];
  held.beyond = ::thinned(held);
  held.tiles = with(held.tiles, applied.patches);
  held.mask = nullptr;
  held.facts.masked = true;
  held.facts.density = PALETTE::WHOLE;
  return edit(STACKED, applied.before, std::move(after), ACT::APPLY);
}
