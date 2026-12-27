// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer ALPHA = COMPOSITE::JOIN::ROUNDING;
constexpr Integer COLOUR = ALPHA * PALETTE::WHOLE;

auto apart(Colour one, Colour other) -> Flag {
  const auto wide = [&](Channel mine, Channel theirs) {
    return std::abs(Integer(mine) * one.alpha - Integer(theirs) * other.alpha) >
           ::COLOUR;
  };
  return std::abs(Integer(one.alpha) - Integer(other.alpha)) > ::ALPHA ||
         wide(one.red, other.red) || wide(one.green, other.green) ||
         wide(one.blue, other.blue);
}

struct Pair {
  Tile old, now;
};

auto pixels(const Tile &tile) -> const Pixels & {
  static const Pixels CLEAR{};
  return tile ? *tile : CLEAR;
}

auto seen(const Pair &under, const Pair &shown) -> Flag {
  const Pixels &old = ::pixels(under.old), &now = ::pixels(under.now);
  const Pixels &before = ::pixels(shown.old), &after = ::pixels(shown.now);
  for (Whole place = 0; place < old.size(); ++place)
    if (before[place] != after[place] && ::apart(old[place], now[place]))
      return true;
  return false;
}

auto shown(const Edit &edit, Whole tile) -> Pair {
  return {
    COMPOSITE::tile(edit.before, tile), COMPOSITE::tile(edit.after, tile)};
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::rebased(const Work &work) -> Flag {
  const auto &[kind, before, after, corner, act] = work.edit;
  return std::ranges::any_of(after.layers, [&](const Layer &layer) {
    const Whole base = TREE::base(before, layer.number);
    return layer.number != work.answer.into && base != 0 &&
           (std::ranges::contains(work.answer.layers, base) ||
            TREE::base(after, layer.number) != base);
  });
}

auto PHOTO::COMPOSITE::JOIN::moved(const Work &work, Whole tile) -> Flag {
  const auto &[kind, before, after, corner, act] = work.edit;
  const auto &[refusal, layer, layers, into, way, name] = work.answer;
  if (work.rebased) {
    const Pair pair = ::shown(work.edit, tile);
    return pair.old != pair.now && ::seen(pair, pair);
  }
  const Whole now = place(after, into) + 1;
  const Whole over = after.layers.size() - now, all = before.layers.size();
  const Whole old = std::max(all - over, place(before, layers.back()) + 1);
  const Pair under{
    COMPOSITE::tile(before, tile, {0, old}),
    COMPOSITE::tile(after, tile, {0, now})};
  if (under.old == under.now || !::seen(under, under)) return false;
  return old == all || ::seen(under, ::shown(work.edit, tile));
}
