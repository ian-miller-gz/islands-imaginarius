// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "../bake.hpp"
#include "tools.coat.hpp"
#include "tools.vector.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto turn(const Matrix &lie) -> PATH::Turn {
  const auto &[a, b, c, d, e, f, g, h, i] = lie.rows;
  return {a / i, d / i, b / i, e / i, c / i, f / i};
}

auto flat(const Matrix &lie) -> Flag {
  constexpr double LEAST = 1e-9;
  return std::abs(lie.rows[6]) < LEAST && std::abs(lie.rows[7]) < LEAST;
}

auto drawable(const Recipe &rule) -> Flag {
  return rule.name != "type" || RECIPE::LETTERS::stands(rule);
}

auto drawn(
  const Picture &picture, Whole number, const Rule &rule,
  const WORK::Share &share) -> Tiles {
  Picture alone = picture;
  aim(alone, number, {}, BODY);
  alone.selection = nullptr;
  Layer &layer = alone.layers[place(alone, number)];
  layer.tiles = {alone.size, nullptr};
  layer.facts.locked = layer.facts.paint = layer.facts.clear = false;
  const auto work = BAKE::begin(alone, {.rule = rule, .kept = true});
  share(
    BAKE::parts(*work), [&](Whole part) { return BAKE::turn(*work, part); });
  return PICTURE::layer(BAKE::done(*work), number).tiles;
}

void filled(
  const Layer &old, Layer &now, const Matrix &lie, const WORK::Share &share) {
  if (!old.rule || RECIPE::row(old.rule->name) == nullptr) return;
  now.rule = RECIPE::FILLS::turned(old.rule, ::turn(lie));
  now.tiles = TOOLS::COAT::tiles(now.tiles.size, now.rule, share);
}

}  // namespace

auto PHOTO::TOOLS::VECTOR::follow(
  Picture &picture, Whole layer, const Rule &old, const Matrix *lie,
  const WORK::Share &share) -> Flag {
  const Flag known = lie != nullptr && ::flat(*lie) &&
                     RECIPE::VECTOR::figure(old->name) != nullptr;
  const Rule rule = known ? RECIPE::VECTOR::turned(old, ::turn(*lie)) : nullptr;
  Layer &now = picture.layers[place(picture, layer)];
  now.rule = rule;
  if (!rule) now.form = PIXEL;
  if (rule && ::drawable(*rule)) {
    now.tiles = ::drawn(picture, layer, rule, share);
    now.beyond = nullptr;
  }
  return rule != nullptr;
}

auto PHOTO::TOOLS::VECTOR::follow(
  Edit &edit, const Matrix &lie, const WORK::Share &share) -> Whole {
  Whole lost = 0;
  for (Whole each = 0; each < edit.after.layers.size(); ++each) {
    const Layer &old = edit.before.layers[each];
    if (old.form == FILL) ::filled(old, edit.after.layers[each], lie, share);
    if ((old.form != PICTURE::TYPE && old.form != SHAPE) || !old.rule) continue;
    edit.after.layers[each].form = old.form;
    if (!follow(edit.after, old.number, old.rule, &lie, share)) ++lost;
  }
  return lost;
}
