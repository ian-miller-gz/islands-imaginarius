// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "layers.marks.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Layer;

struct Other {
  STRING::Hot recipe = "", mark = "";
};
constexpr Other OTHERS[] = {
  {"photofilter", "mark.filter"}, {"gradientmap", "mark.ramp"}};

}  // namespace

auto PHOTO::VIEWS::LAYERS::marking(const Layer &layer) -> String {
  if (layer.form == PICTURE::GROUP) return "mark.folder";
  if (layer.form == PICTURE::TYPE) return "mark.type";
  return layer.rule ? mark(layer.rule->name) : "mark.adjust";
}

auto PHOTO::VIEWS::LAYERS::mark(const String &name) -> String {
  for (const auto &[recipe, mark] : ::OTHERS)
    if (name == recipe) return mark;
  const Flag drawn = std::ranges::any_of(
    MARKS::GET::drawings(),
    [&](const MARKS::Drawing &one) { return name == one.name; });
  return drawn ? "mark." + name : "mark.adjust";
}

auto PHOTO::VIEWS::LAYERS::pictured(const Layer &layer) -> Flag {
  return layer.form == PICTURE::PIXEL || layer.form == PICTURE::FILL ||
         layer.form == PICTURE::SHAPE;
}
