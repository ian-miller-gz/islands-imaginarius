// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../recipe.hpp"
#include "tools.pose.internal.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::POSE::reach(const Layer &layer) -> Window {
  const Flag drawn =
    layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE;
  if (!drawn || !layer.rule) return BEYOND::window(layer);
  if (RECIPE::VECTOR::figure(layer.rule->name) == nullptr)
    return BEYOND::window(layer);
  return BEYOND::joined(
    BEYOND::window(layer), RECIPE::VECTOR::reach(*layer.rule));
}
