// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>
#include <utility>

#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::COMPOSITE::JOIN;

constexpr STRING::Hot DOWN = "act.merge.down", GROUPED = "act.merge.group";
constexpr STRING::Hot CLIPPED = "act.merge.clip";

auto drawn(const Layer &layer) -> Flag {
  return layer.form != GROUP && layer.form != ADJUSTMENT;
}

auto clipped(const Picture &picture, Whole base) -> Vector<Whole> {
  Vector<Whole> layers{base};
  if (layer(picture, base).form == ADJUSTMENT) return layers;
  for (const Layer &layer : picture.layers)
    if (layer.facts.shown && TREE::base(picture, layer.number) == base)
      layers.push_back(layer.number);
  return layers;
}

auto grouped(const Picture &picture, Whole group) -> Answer {
  if (TREE::span(picture, group).count == 1)
    return {.refusal = NOTHING, .act = ::GROUPED};
  return answered(picture, {group}, group, ::GROUPED);
}

auto next(const Picture &picture, Whole layer) -> const Layer * {
  const Whole found = place(picture, layer);
  if (found == PHOTO::NONE || found == 0) return nullptr;
  const Layer &under = picture.layers[found - 1];
  return under.facts.group == picture.layers[found].facts.group ? &under
                                                                : nullptr;
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::within(
  const Picture &picture, const Vector<Whole> &layers) -> Vector<Whole> {
  Vector<Whole> held;
  for (const Whole root : TREE::roots(picture, layers)) {
    const auto [from, count] = TREE::span(picture, root);
    for (Whole at = from; at < from + count; ++at)
      held.push_back(picture.layers[at].number);
  }
  return held;
}

auto PHOTO::COMPOSITE::JOIN::answered(
  const Picture &picture, const Vector<Whole> &roots, Whole into,
  STRING::Hot act) -> Answer {
  Vector<Whole> held = within(picture, roots);
  for (const Whole one : held | std::views::reverse) {
    const Facts &facts = layer(picture, one).facts;
    if (!facts.shown && std::ranges::contains(roots, one))
      return {.refusal = HIDDEN, .layer = one, .act = act};
    if (facts.locked || (one == into && facts.paint))
      return {.refusal = LOCKED, .layer = one, .act = act};
  }
  if (std::ranges::none_of(
        held, [&picture](Whole one) { return ::drawn(layer(picture, one)); }))
    return {.refusal = MADE, .act = act};
  return {.layers = std::move(held), .into = into, .act = act};
}

auto PHOTO::COMPOSITE::JOIN::down(const Picture &picture, Whole layer)
  -> Answer {
  if (PICTURE::layer(picture, layer).form == GROUP)
    return ::grouped(picture, layer);
  if (const Vector<Whole> all = ::clipped(picture, layer); all.size() > 1)
    return answered(picture, all, layer, ::CLIPPED);
  const Layer *under = ::next(picture, layer);
  if (under == nullptr) return {.refusal = NOTHING, .act = ::DOWN};
  if (!::drawn(*under)) return {.refusal = MADE, .act = ::DOWN};
  return answered(picture, {under->number, layer}, under->number, ::DOWN);
}
