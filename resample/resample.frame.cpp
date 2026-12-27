// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <memory>

#include "../recipe.hpp"
#include "resample.frame.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::RESAMPLE::FRAMES;
using COMPOSITE::Levels;

auto near(const Frame &frame, const Levels &levels)
  -> std::span<const Picture> {
  Whole count = 1;
  while (count <= depth(frame) &&
         levels.pictures[count].size == COMPOSITE::halved(frame.from, count))
    ++count;
  return {levels.pictures.data(), count};
}

void veiled(
  const Frame &frame, const Levels &levels, Selection &held,
  const Selection &(*of)(const Picture &one, Whole layer), Whole layer) {
  if (!held) return;
  Vector<Cover> covers;
  for (const Picture &one : ::near(frame, levels))
    if (const Selection &found = of(one, layer)) covers.push_back(*found);
  held = std::make_shared<const Cover>(laid(frame, covers));
}

void bodied(
  const Frame &frame, const Levels &levels, Layer &layer, Whole place) {
  Vector<Tiles> planes;
  for (const Picture &one : ::near(frame, levels))
    planes.push_back(one.layers[place].tiles);
  layer.tiles = laid(frame, planes);
  layer.effects = RECIPE::STYLE::scaled(layer.effects, longer(frame));
  if (layer.form != TYPE && layer.form != SHAPE) return;
  layer.form = PIXEL;
  layer.rule = nullptr;
}

auto masked(const Picture &one, Whole layer) -> const Selection & {
  return one.layers[layer].mask;
}

auto selected(const Picture &one, Whole) -> const Selection & {
  return one.selection;
}

auto saved(const Picture &one, Whole each) -> const Selection & {
  static const Selection none;
  return one.level == 0 ? one.saved[each].mask : none;
}

}  // namespace

auto PHOTO::RESAMPLE::FRAMES::framed(
  const Picture &picture, const Levels &levels, const Want &want,
  const String &act, const WORK::Share &share) -> Edit {
  const Frame frame = begin(picture.size, want, share);
  Levels held = levels;
  COMPOSITE::follow(held, picture, depth(frame), share);
  Picture after = picture;
  after.size = want.size;
  if (want.dots > 0) after.dots = want.dots;
  for (Whole each = 0; each < after.layers.size(); ++each) {
    if (after.layers[each].beyond) {
      after.layers[each] = spread(picture.layers[each], want, share);
      continue;
    }
    ::bodied(frame, held, after.layers[each], each);
    ::veiled(frame, held, after.layers[each].mask, ::masked, each);
  }
  for (Whole each = 0; each < after.saved.size(); ++each)
    ::veiled(frame, held, after.saved[each].mask, ::saved, each);
  ::veiled(frame, held, after.selection, ::selected, 0);
  after.guides = guides(frame, picture.guides);
  return edit(FRAMED, picture, std::move(after), act);
}

auto PHOTO::RESAMPLE::FRAMES::guides(
  const Frame &frame, const Vector<Guide> &from) -> Vector<Guide> {
  if (!frame.flat && !exact(frame.want.lie)) return {};
  const auto &[a, b, c, d, e, f, g, h, i] = frame.want.lie.rows;
  Vector<Guide> made;
  for (const auto &[upright, at] : from) {
    const Flag stays = std::abs(a) > std::abs(b);
    const double across = (upright ? a : b) * at + c;
    const double down = (upright ? d : e) * at + f;
    const Flag stands = stays == upright;
    made.push_back({stands, Float(stands ? across : down)});
  }
  return made;
}
