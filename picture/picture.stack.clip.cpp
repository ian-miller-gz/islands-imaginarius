// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto PHOTO::PICTURE::STACK::clipped(
  const Picture &picture, const Vector<Whole> &layers, Flag on) -> Edit {
  Picture after = picture;
  for (const Whole layer : layers)
    if (const Whole found = place(after, layer); found != NONE)
      after.layers[found].facts.clipped = on;
  return landed(picture, std::move(after), ACT::CLIP);
}

auto PHOTO::PICTURE::STACK::clipped(
  const Picture &picture, Whole layer, Flag on) -> Edit {
  return clipped(picture, Vector<Whole>{layer}, on);
}

auto PHOTO::PICTURE::STACK::clippable(const Picture &picture, Whole layer)
  -> Flag {
  const Whole found = place(picture, layer);
  if (found == NONE) return false;
  Picture tried = picture;
  tried.layers[found].facts.clipped = true;
  const Whole base = TREE::base(tried, layer);
  return base != 0 && PICTURE::layer(tried, base).form != ADJUSTMENT;
}
