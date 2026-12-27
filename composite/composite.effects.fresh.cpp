// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <optional>
#include <utility>

#include "composite.effects.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::COMPOSITE::EFFECTS;
using COMPOSITE::Sheet;
namespace STYLE = RECIPE::STYLE;

constexpr Float FULL = PALETTE::WHOLE, HUNDRED = 100.0f;

struct Near {
  const Source &source;
  Whole first = 0, wide = 0;
  Vector<std::optional<Shade>> held;

  auto at(Whole tile) -> const Shade & {
    const Integer across = Integer(PICTURE::across(source.size));
    const Integer reach = Integer(source.reach), middle = Integer(first);
    const Integer x = Integer(tile) % across - middle % across + reach;
    const Integer y = Integer(tile) / across - middle / across + reach;
    const Whole place = Whole(y) * wide + Whole(x);
    std::optional<Shade> &one = held[place];
    if (!one)
      one = covered(source.tiles[place], source.shades[place], source.density);
    return *one;
  }
};

auto sheet(const Recipe &recipe, const Shade &by) -> Sheet {
  const Whole at = 2;
  const Vector<Float> &told = recipe.values;
  const Colour colour{
    Channel(told[at]), Channel(told[at + 1]), Channel(told[at + 2]),
    PALETTE::WHOLE};
  return {
    .tile = tile(colour),
    .mask = by == whole() ? nullptr : by,
    .blend = Blend(Whole(told[0])),
    .weight = told[1] / ::HUNDRED * (told[at + 3] / ::FULL)};
}

struct Making {
  const Source &source;
  RECIPE::EDGE::Shape shape;
  Window window;
  Cut frame;
  Made made;

  void lay(const Rule &rule, STYLE::Side side) {
    const auto plane =
      STYLE::row(rule->name)->cover({*rule, shape, window, source.level, side});
    const Flag beneath = side == STYLE::BENEATH;
    const Shade by = beneath ? cut(plane, frame) : shaded(plane);
    if (by)
      (beneath ? made.beneath : made.within).push_back(::sheet(*rule, by));
  }
};

auto framed(const Source &source, Cell from, const Shade &shape) -> Cut {
  const Whole x = Whole(from.x), y = Whole(from.y);
  return {
    .shape = shape,
    .fill = source.plain ? Float(source.fill) / ::FULL : 0.0f,
    .w = std::min(SIDE, source.size.w - x),
    .h = std::min(SIDE, source.size.h - y)};
}

}  // namespace

auto PHOTO::COMPOSITE::EFFECTS::fresh(const Source &source, Whole tile)
  -> Made {
  const Whole wide = source.reach * 2 + 1;
  ::Near near{source, tile, wide, Vector<std::optional<Shade>>(wide * wide)};
  const Shade shape = near.at(tile);
  const Cell from = corner(source.size, tile);
  const Integer side = Integer(SIDE);
  ::Making making{
    .source = source,
    .shape = {source.size, [&near](Whole one) { return near.at(one); }},
    .window = {from, {from.x + side, from.y + side}},
    .frame = ::framed(source, from, shape),
    .made = {.bare = opaque(source.tiles[wide * wide / 2]), .shape = shape}};
  for (const Rule &rule : source.effects) {
    if (!STYLE::shown(*rule)) continue;
    const STYLE::Row &row = *STYLE::row(rule->name);
    if (row.beneath && shape != whole()) making.lay(rule, STYLE::BENEATH);
    if (row.within && shape) making.lay(rule, STYLE::WITHIN);
  }
  return std::move(making.made);
}
