// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sample.hpp"

#include <iterator>
#include <utility>

#include "sample.rules.hpp"
#include "sample.scene.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::SAMPLE;

constexpr Paint PAINTS[] = {sky, sun, hills, lake, trees};
constexpr Whole PAINTED = std::size(PAINTS);
constexpr Whole SUN = 1;

struct Made {
  std::array<Vector<Tile>, PAINTED> tiles;
  Vector<Shade> mask;
};

auto worked(const Scene &scene, const WORK::Share &share) -> Made {
  const Whole count = PICTURE::tiles(scene.size);
  Made made;
  for (Vector<Tile> &table : made.tiles) table.resize(count);
  made.mask.resize(count);
  static_cast<void>(share((PAINTED + 1) * count, [&](Whole part) {
    const Whole layer = part / count, tile = part % count;
    if (layer == PAINTED)
      made.mask[tile] = shaded(scene, tile);
    else
      made.tiles[layer][tile] = painted(scene, PAINTS[layer], tile);
    return true;
  }));
  return made;
}

auto pictured(Size size, const Names &names, Made made) -> Picture {
  Picture picture = create(size);
  Vector<Layer> &layers = picture.layers;
  layers.clear();
  const String called[] = {
    names.sky, names.sun, names.hills, names.lake, names.trees};
  for (Whole one = 0; one < ::PAINTED; ++one)
    layers.push_back(
      {.facts = {.name = called[one]},
       .tiles = {
         picture.size,
         std::make_shared<const Vector<Tile>>(std::move(made.tiles[one]))}});
  layers[::SUN].facts.blend = SCREEN;
  layers.push_back(curved(picture.size, names.curves, std::move(made.mask)));
  layers.push_back(vivid(picture.size, names.hue));
  picture.next = 1;
  for (Layer &layer : layers) layer.number = picture.next++;
  picture.aimed = layers.back().number;
  return picture;
}

}  // namespace

auto PHOTO::SAMPLE::picture(
  const Names &names, const FONTS::Face &face, Size size,
  const WORK::Share &share) -> Picture {
  const Scene stands = scene(create(size).size);
  Picture picture = ::pictured(stands.size, names, ::worked(stands, share));
  picture = titled(picture, names, face, share);
  picture.aimed = ::PAINTED;
  return picture;
}
