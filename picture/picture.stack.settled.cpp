// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto kept(
  const Picture &before, const Picture &after, Whole layer,
  const STACK::Origins &origins) -> Flag {
  const auto origin = [&origins](Whole number) {
    const auto found = origins.find(number);
    return found == origins.end() ? number : found->second;
  };
  const Whole now = TREE::base(after, layer);
  if (now == 0 || PICTURE::layer(after, now).form == ADJUSTMENT) return false;
  const Whole old = TREE::base(before, origin(layer));
  if (old == 0 || old == origin(now)) return true;
  const Whole stands = place(after, old);
  if (stands == NONE) return false;
  const auto [from, count] = TREE::span(after, now);
  return TREE::base(after, old) == now ||
         (stands >= from && stands < from + count);
}

auto over(const Picture &picture, Whole place, const Vector<Whole> &past)
  -> const Layer * {
  const Whole group = picture.layers[place].facts.group;
  for (Whole next = place + 1; next < picture.layers.size(); ++next) {
    const Layer &one = picture.layers[next];
    if (one.number == group) return nullptr;
    if (one.facts.group == group && !std::ranges::contains(past, one.number))
      return &one;
  }
  return nullptr;
}

}  // namespace

void PHOTO::PICTURE::STACK::joined(
  const Picture &before, Picture &after, const Vector<Whole> &newcomers) {
  for (const Whole newcomer : newcomers) {
    const Whole stands = place(after, newcomer);
    if (stands == NONE) continue;
    Layer &layer = after.layers[stands];
    const Layer *next = ::over(after, stands, newcomers);
    if (next == nullptr || !next->facts.clipped) continue;
    const Whole base = TREE::base(before, next->number);
    const Whole under = place(after, base);
    if (under == NONE || std::ranges::contains(newcomers, base)) continue;
    if (after.layers[under].facts.group == layer.facts.group)
      layer.facts.clipped = true;
  }
}

void PHOTO::PICTURE::STACK::settle(
  const Picture &before, Picture &after, const Origins &origins) {
  for (Whole place = 0; place < after.layers.size(); ++place) {
    const Layer &layer = after.layers[place];
    if (layer.facts.clipped && !::kept(before, after, layer.number, origins))
      after.layers[place].facts.clipped = false;
  }
}

auto PHOTO::PICTURE::STACK::landed(
  const Picture &before, Picture after, STRING::Hot act, const Origins &origins)
  -> Edit {
  if (
    after.layers.empty() || after.layers.size() > MOST || !TREE::agreed(after))
    return edit(STACKED, before, before, act);
  settle(before, after, origins);
  return edit(STACKED, before, std::move(after), act);
}
