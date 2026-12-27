// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using PICTURE::Layer;

struct Open {
  Whole number = 0;
  Flag freed = false;
};

struct Tree {
  Grown grown;
  Vector<Open> open = {{}};
  Flag matched = true;
};

auto left(const Entry &entry) -> Flag { return entry.bent && !entry.rule; }

void formed(Layer &layer, const Entry &entry, Flag group) {
  if (group) return void(layer.form = PICTURE::GROUP);
  const Flag fill = entry.rule && entry.rule->name == RECIPE::FILLS::SOLID;
  if (!fill || !entry.cut) layer.rule = entry.rule;
  if (layer.rule) layer.form = fill ? PICTURE::FILL : PICTURE::ADJUSTMENT;
  if (layer.form != PICTURE::ADJUSTMENT) layer.effects = entry.effects;
}

void placed(Tree &tree, const Entry &entry, Whole at) {
  const Flag group = entry.section == OPENED || entry.section == FOLDED;
  Whole number = 0;
  if (group && tree.open.size() > 1) {
    number = tree.open.back().number;
    tree.open.pop_back();
  } else if (group) {
    tree.matched = false;
    return;
  }
  Open &open = tree.open.back();
  Layer layer{.number = number == 0 ? tree.grown.next++ : number};
  layer.facts = entry.facts;
  if (!layer.facts.clipped) open.freed = ::left(entry);
  if (::left(entry)) return void(tree.grown.lost = true);
  layer.facts.clipped = layer.facts.clipped && !open.freed;
  layer.facts.group = open.number;
  ::formed(layer, entry, group);
  tree.grown.lost = tree.grown.lost || entry.lost || entry.near ||
                    (entry.old && !entry.styled) ||
                    layer.effects.size() != entry.effects.size();
  tree.grown.layers.push_back(std::move(layer));
  tree.grown.from.push_back(at);
}

void levelled(Grown &grown) {
  Vector<Layer> layers;
  Vector<Whole> from;
  for (Whole at = 0; at < grown.layers.size(); ++at) {
    Layer &layer = grown.layers[at];
    if (layer.form == PICTURE::GROUP) continue;
    layer.facts.group = 0;
    if (layer.facts.blend == PICTURE::PASS) layer.facts.blend = PICTURE::NORMAL;
    layers.push_back(std::move(layer));
    from.push_back(grown.from[at]);
  }
  grown = {std::move(layers), std::move(from), true, grown.next};
}

}  // namespace

auto PHOTO::PSD::grown(const Vector<Entry> &entries) -> Grown {
  Tree tree;
  for (Whole at = 0; at < entries.size(); ++at)
    if (entries[at].section == BOTTOM)
      tree.open.push_back({tree.grown.next++});
    else
      ::placed(tree, entries[at], at);
  if (!tree.matched || tree.open.size() != 1) ::levelled(tree.grown);
  return std::move(tree.grown);
}
