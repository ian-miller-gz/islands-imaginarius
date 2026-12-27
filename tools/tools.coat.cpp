// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.coat.hpp"

#include <utility>

#include "../bake.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::COAT::tiles(
  Size size, const Rule &rule, const WORK::Share &share) -> Tiles {
  if (rule->name == RECIPE::FILLS::SOLID)
    return filled(size, RECIPE::FILLS::colour(*rule));
  Picture alone;
  alone.size = size;
  alone.layers = {
    {.number = alone.aimed, .tiles = {size, nullptr}, .form = FILL}};
  const auto work = BAKE::begin(alone, {.rule = rule, .kept = true});
  share(
    BAKE::parts(*work), [&](Whole part) { return BAKE::turn(*work, part); });
  return BAKE::done(*work).layers.front().tiles;
}

auto PHOTO::TOOLS::COAT::added(
  const Picture &picture, const Rule &rule, const String &title,
  const WORK::Share &share) -> Picture {
  Picture after = STACK::made(picture, FILL, rule, title).after;
  if (after.layers.size() == picture.layers.size()) return picture;
  return remade(after, rule, share);
}

auto PHOTO::TOOLS::COAT::remade(
  const Picture &picture, const Rule &rule, const WORK::Share &share)
  -> Picture {
  Picture after = picture;
  const Whole at = place(after, after.aimed);
  if (at == NONE || after.layers[at].form != FILL) return after;
  after.layers[at].rule = rule;
  after.layers[at].tiles = tiles(after.size, rule, share);
  return after;
}
