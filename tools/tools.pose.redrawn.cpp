// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.pose.internal.hpp"
#include "tools.vector.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

void PHOTO::TOOLS::POSE::redrawn(
  Picture &picture, const Vector<Whole> &layers, const Lie &lie,
  const WORK::Share &share) {
  for (const Whole number : layers) {
    const Layer &layer = PICTURE::layer(picture, number);
    const Flag drawn =
      layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE;
    if (!drawn || !layer.rule || !bodied(picture, layer)) continue;
    const Rule rule = layer.rule;
    static_cast<void>(VECTOR::follow(
      picture, number, rule, lie.lie ? &*lie.lie : nullptr, share));
  }
}
