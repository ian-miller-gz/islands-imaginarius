// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <span>

#include "../cartridge.hpp"
#include "composite.changed.internal.hpp"
#include "composite.stack.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::COMPOSITE::WALK;

auto children(const Walk &walk, Whole from, Whole to, Whole group)
  -> Vector<Child> {
  Vector<Child> made;
  for (Whole place = to; place > from; --place) {
    if (walk.picture.layers[place - 1].facts.group == group)
      made.push_back({place - 1, place - 1});
    else if (!made.empty())
      made.back().from = place - 1;
  }
  const COMPOSITE::Run &run = walk.run;
  std::erase_if(made, [&run](const Child &one) {
    return one.place < run.from || one.from >= run.from + run.count;
  });
  std::ranges::reverse(made);
  return made;
}

auto of(const Walk &walk, const Child &child) -> const Layer & {
  return walk.picture.layers[child.place];
}

auto clipped(Walk &walk, const Child &base, Children over) -> Flag {
  const Whole count = walk.made.sheets.size();
  const Layer &layer = ::of(walk, base);
  walk.made.sheets.push_back({.act = COMPOSITE::OPEN});
  laid(walk, base, {.blend = layer.form == GROUP ? PASS : NORMAL});
  const Whole bare = walk.made.sheets.size();
  if (bare > count + 1)
    for (const Child &one : over)
      if (const Layer &its = ::of(walk, one); COMPOSITE::seen(its))
        laid(walk, one, {its.facts.blend, weight(its), true});
  if (walk.made.sheets.size() == bare) {
    cut(walk, count);
    return false;
  }
  const Blend blend = layer.facts.blend == PASS ? NORMAL : layer.facts.blend;
  walk.made.sheets.push_back(
    {.act = COMPOSITE::CLOSE, .blend = blend, .weight = weight(layer)});
  return true;
}

void based(Walk &walk, const Child &base, Children over) {
  const Layer &layer = ::of(walk, base);
  if (!COMPOSITE::seen(layer)) return;
  if (!walk.aid.bare && COMPOSITE::EFFECTS::styled(layer))
    return styled(walk, base, over, {});
  const Flag held = std::ranges::any_of(over, [&walk](const Child &one) {
    return COMPOSITE::seen(::of(walk, one));
  });
  if (held && ::clipped(walk, base, over)) return;
  const Blend blend = layer.facts.blend;
  laid(walk, base, {held && blend == PASS ? NORMAL : blend, weight(layer)});
}

}  // namespace

void PHOTO::COMPOSITE::WALK::members(
  Walk &walk, Whole from, Whole to, Whole group) {
  const Vector<Child> all = ::children(walk, from, to, group);
  for (Whole each = 0; each < all.size();) {
    const Whole base = each++;
    const Layer &layer = ::of(walk, all[base]);
    const Flag bears =
      !layer.facts.clipped && (layer.form != ADJUSTMENT || !layer.facts.shown);
    while (bears && each < all.size() && ::of(walk, all[each]).facts.clipped)
      ++each;
    ::based(walk, all[base], Children(all).subspan(base + 1, each - base - 1));
  }
}
