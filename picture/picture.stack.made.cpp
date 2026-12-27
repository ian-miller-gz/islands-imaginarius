// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cctype>
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

template <typename Change>
auto turned(const Picture &picture, Whole layer, STRING::Hot act, Change change)
  -> Edit {
  Picture after = picture;
  const Whole found = place(picture, layer);
  if (found != NONE) change(after, after.layers[found]);
  return edit(STACKED, picture, std::move(after), act);
}

auto named(const Rule &rule) -> String {
  String name = rule ? rule->name : "Layer";
  for (char &letter : name)
    if (letter == '.') letter = ' ';
  if (!name.empty())
    name.front() = char(std::toupper(static_cast<unsigned char>(name.front())));
  return name;
}

}  // namespace

auto PHOTO::PICTURE::STACK::masked(
  const Picture &picture, Whole layer, Selection mask) -> Edit {
  const STRING::Hot act = mask ? ACT::MASK : ACT::UNMASK;
  return ::turned(picture, layer, act, [&](Picture &after, Layer &held) {
    const Flag first = !held.mask && mask;
    held.mask = std::move(mask);
    if (first) held.facts.masked = true;
    if (first) aim(after, layer, picture.chosen, MASK);
  });
}

auto PHOTO::PICTURE::STACK::ruled(
  const Picture &picture, Whole layer, Rule rule) -> Edit {
  const String act = rule ? rule->name + ".title" : "";
  return ::turned(picture, layer, act.c_str(), [&](Picture &, Layer &held) {
    if (held.form == ADJUSTMENT) held.rule = std::move(rule);
  });
}

auto PHOTO::PICTURE::STACK::styled(
  const Picture &picture, Whole layer, Vector<Rule> effects) -> Edit {
  return ::turned(picture, layer, ACT::STYLE, [&](Picture &, Layer &held) {
    held.effects = std::move(effects);
  });
}

auto PHOTO::PICTURE::STACK::made(
  const Picture &picture, Form form, Rule rule, const String &title) -> Edit {
  Vector<String> names;
  for (const Layer &layer : picture.layers) names.push_back(layer.facts.name);
  Layer layer = form == GROUP ? holding(picture) : blank(picture);
  const String act = rule            ? rule->name + ".title"
                     : form == GROUP ? ACT::HOLDER
                                     : ACT::NEW;
  if (form != GROUP && form != PIXEL)
    layer.facts.name =
      PALETTE::NAMES::next(names, title.empty() ? ::named(rule) : title);
  layer.form = form;
  layer.rule = std::move(rule);
  Picture after = picture;
  if (form == ADJUSTMENT || form == FILL) {
    layer.mask = picture.selection;
    after.selection = nullptr;
  }
  after = added(after, layer).after;
  if (place(after, layer.number) == NONE) after = picture;
  return edit(STACKED, picture, std::move(after), act);
}

auto PHOTO::PICTURE::STACK::rasterized(const Picture &picture, Whole layer)
  -> Edit {
  return ::turned(picture, layer, ACT::RASTER, [&](Picture &, Layer &held) {
    if (held.form == PIXEL || held.form == GROUP || held.form == ADJUSTMENT)
      return;
    held.form = PIXEL;
    held.rule = nullptr;
  });
}
