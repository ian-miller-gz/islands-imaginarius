// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "picture.beyond.hpp"
#include "picture.frame.hpp"

namespace {

using namespace PHOTO;
using namespace PHOTO::PICTURE;

void made(FRAME::Work &work, const Tiles &old) {
  const Size size = work.after.size;
  Tile tile =
    regathered(old, {work.frame.x, work.frame.y}, across(size), work.next);
  tile = cut(tile, size, work.next);
  if (tile) work.patches.push_back({work.next, std::move(tile)});
}

void laid(FRAME::Work &work) {
  work.after.layers[work.layer].tiles =
    with({work.after.size, nullptr}, work.patches);
  work.patches.clear();
  work.next = 0;
  ++work.layer;
}

auto kept(const FRAME::Work &work) -> Window {
  constexpr Integer FAR = 2 * Integer(MOST);
  const auto &[x, y, w, h] = work.frame;
  const Integer east = x + Integer(w), south = y + Integer(h);
  const auto &[wide, deep] = work.before.size;
  return {
    {x > 0 ? x : -FAR, y > 0 ? y : -FAR},
    {east < Integer(wide) ? east : FAR, south < Integer(deep) ? south : FAR}};
}

void shifted(const FRAME::Work &work, Selection &held) {
  if (held)
    held = std::make_shared<const Cover>(
      shifted(*held, -work.frame.x, -work.frame.y, work.after.size));
}

void carried(FRAME::Work &work) {
  Picture &after = work.after;
  ::shifted(work, after.selection);
  for (Whole each = 0; each < after.layers.size(); ++each) {
    Layer &layer = after.layers[each];
    ::shifted(work, layer.mask);
    if (layer.beyond)
      layer = BEYOND::framed(
        work.before.layers[each], {work.frame.x, work.frame.y}, after.size,
        ::kept(work));
  }
  for (Saved &saved : after.saved) ::shifted(work, saved.mask);
  for (Guide &guide : after.guides)
    guide.at -= Float(guide.upright ? work.frame.x : work.frame.y);
}

}  // namespace

auto PHOTO::PICTURE::FRAME::begin(const Picture &picture, const Frame &frame)
  -> Work {
  Work work{picture, picture, frame, 0, 0, {}, {}};
  work.after.size = {frame.w, frame.h};
  work.edit = {FRAMED, picture, picture};
  return work;
}

auto PHOTO::PICTURE::FRAME::turn(Work &work, Whole tiles) -> Flag {
  const Whole all = PICTURE::tiles(work.after.size);
  while (work.layer < work.before.layers.size()) {
    const Tiles &old = work.before.layers[work.layer].tiles;
    if (!old.table) work.next = all;
    for (; tiles > 0 && work.next < all; --tiles, ++work.next)
      ::made(work, old);
    if (work.next < all) return false;
    ::laid(work);
  }
  ::carried(work);
  work.edit = edit(FRAMED, work.before, std::move(work.after));
  work.edit.corner = {work.frame.x, work.frame.y};
  return true;
}

auto PHOTO::PICTURE::FRAME::done(Work &work) -> Edit {
  return std::move(work.edit);
}
