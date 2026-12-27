// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "tools.clip.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto alone(const TOOLS::CLIP::Clip &clip) -> Picture {
  Picture made;
  made.size = clip.size;
  made.layers.push_back({.number = 1, .tiles = clip.tiles});
  made.selection = clip.mask;
  return made;
}

auto emptied(const Picture &picture, Flag copy) -> Picture {
  Picture after = picture;
  if (!picture.piece) {
    if (!copy) after = TOOLS::CLIP::cleared(picture).after;
  } else if (copy) {
    PIECE::Work work = PIECE::begin(picture);
    PIECE::turn(work, NONE);
    after = PIECE::done(work).after;
  } else {
    after.piece = nullptr;
  }
  after.selection = nullptr;
  return after;
}

auto alone(const Cover &cover, Cell from, Size size) -> Cover {
  Vector<Dab> all;
  for (Whole tile = 0; tile < tiles(size); ++tile)
    all.push_back({tile, whole()});
  return both(with(Cover{size}, all), shifted(cover, -from.x, -from.y, size));
}

auto bare(Size size) -> Selection {
  return std::make_shared<const Cover>(Cover{size});
}

}  // namespace

void PHOTO::TOOLS::POSE::outlined(Held &held, const COMPOSITE::Levels &levels) {
  const Picture &before = held.before;
  const Window box = PICTURE::box(*before.selection);
  const Size size{Whole(box.to.x - box.from.x), Whole(box.to.y - box.from.y)};
  held.from = box.from;
  held.rest = levels;
  held.rest.pictures.front() = before;
  for (Picture &rest : held.rest.pictures)
    rest.selection = before.face == QUICK ? ::bare(rest.size) : nullptr;
  held.body.pictures.front() = create(size);
  held.body.pictures.front().selection =
    selection(::alone(*before.selection, box.from, size));
  held.boxes = {window(size)};
}

void PHOTO::TOOLS::POSE::picked(Held &held, const WORK::Share &share) {
  const Picture &before = held.before;
  TOOLS::CLIP::Work work = TOOLS::CLIP::begin(before, false);
  TOOLS::CLIP::turn(work, NONE);
  const TOOLS::CLIP::Clip clip = TOOLS::CLIP::done(work);
  held.from = clip.from;
  held.rest.pictures.front() = ::emptied(before, held.copy);
  held.body.pictures.front() = ::alone(clip);
  if (before.piece && !before.piece->chosen)
    held.body.pictures.front().selection = nullptr;
  held.layers = {before.piece ? before.piece->layer : before.aimed};
  held.boxes = {TOOLS::POSE::drawn(clip.tiles, share)};
}
