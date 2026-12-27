// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "composite.stack.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::COMPOSITE::WALK;
using COMPOSITE::Sheet;

auto masked(const Layer &layer, Whole tile, Sheet &sheet) -> Flag {
  static const Shade none = std::make_shared<const Cells>(Cells{});
  if (!layer.mask || !layer.facts.masked || layer.facts.density == 0)
    return true;
  sheet.mask = shade(*layer.mask, tile);
  if (sheet.mask == whole()) {
    sheet.mask = nullptr;
    return true;
  }
  sheet.density = layer.facts.density;
  if (!sheet.mask) sheet.mask = none;
  return sheet.mask != none || sheet.density != PALETTE::WHOLE;
}

void grouped(Walk &walk, const Child &child, Sheet sheet) {
  const Whole number = walk.picture.layers[child.place].number;
  const auto held = [&] { members(walk, child.from, child.place, number); };
  const Flag passed = sheet.blend == PASS && !sheet.atop;
  if (passed && sheet.weight == 1.0f && !sheet.mask) return held();
  const Whole count = walk.made.sheets.size();
  walk.made.sheets.push_back(
    {.act = passed ? COMPOSITE::SAVE : COMPOSITE::OPEN});
  held();
  if (walk.made.sheets.size() == count + 1) return cut(walk, count);
  if (sheet.blend == PASS) sheet.blend = NORMAL;
  sheet.act = COMPOSITE::CLOSE;
  walk.made.sheets.push_back(std::move(sheet));
}

}  // namespace

auto PHOTO::COMPOSITE::WALK::weight(const Layer &layer) -> Float {
  constexpr Float FULL = PALETTE::WHOLE;
  return Float(layer.facts.opacity) / FULL * (Float(layer.facts.fill) / FULL);
}

void PHOTO::COMPOSITE::WALK::cut(Walk &walk, Whole count) {
  walk.made.sheets.resize(count);
  if (walk.made.mark != NONE) walk.made.mark = std::min(walk.made.mark, count);
}

void PHOTO::COMPOSITE::WALK::laid(
  Walk &walk, const Child &child, const How &how) {
  const Layer &layer = walk.picture.layers[child.place];
  if (layer.number == walk.picture.aimed)
    walk.made.mark = walk.made.sheets.size();
  if (!walk.aid.bare && EFFECTS::styled(layer))
    return styled(walk, child, {}, how);
  Sheet sheet{.blend = how.blend, .weight = how.weight, .atop = how.atop};
  if (!::masked(layer, walk.tile, sheet)) return;
  if (layer.form == GROUP) return ::grouped(walk, child, std::move(sheet));
  if (layer.form == ADJUSTMENT) {
    if (!layer.rule || !layer.rule->point) return;
    sheet.act = ADJUST;
    sheet.rule = layer.rule;
  } else {
    sheet.tile = own(walk.picture, layer, walk.tile);
    if (!sheet.tile) return;
  }
  walk.made.sheets.push_back(std::move(sheet));
}
