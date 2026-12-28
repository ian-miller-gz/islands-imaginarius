// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <utility>

#include "../composite.hpp"
#include "../resample.hpp"
#include "../tools.hpp"
#include "../work.hpp"
#include "session.file.opening.hpp"
#include "session.place.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::PICTURE;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr Float READ = 0.8f;

THREADS::Shared<Float> before{0.0f}, share{1.0f};

auto flat(const Picture &picture) -> Tiles {
  Vector<Patch> patches(tiles(picture.size));
  static_cast<void>(WORK::SAVES::share(patches.size(), [&](Whole tile) {
    patches[tile] = {tile, COMPOSITE::tile(picture, tile)};
    return true;
  }));
  return with({picture.size, nullptr}, patches);
}

auto reduced(Tiles tiles, Size to) -> Tiles {
  if (tiles.size == to) return tiles;
  Picture alone = create(tiles.size);
  const FRAMES::Want want{to, FRAMES::scaled(tiles.size, to)};
  alone.layers.front().tiles = std::move(tiles);
  Edit edit = FRAMES::framed(alone, {}, want, "", WORK::SAVES::share);
  return std::move(edit.after.layers.front().tiles);
}

auto seated(const Tiles &tiles, Size canvas, Cell middle) -> Tiles {
  const TOOLS::CLIP::Clip clip{.tiles = tiles, .size = tiles.size};
  const Cell at = PLACE::corner(tiles.size, canvas, middle);
  return TOOLS::CLIP::layered(clip, at, create(canvas)).tiles;
}

auto taken(FILING::Opening &opening) -> Tiles {
  while (!FILING::turn(opening)) continue;
  if (opening.answer != FILING::DONE) return {};
  const Picture &picture = opening.picture;
  const Flag one = opening.image && picture.layers.size() == 1;
  return one ? picture.layers.front().tiles : ::flat(picture);
}

}  // namespace

auto PHOTO::SESSION::PLACE::turn(Work &work) -> Flag {
  const Float files = Float(work.paths.size());
  ::share.store(1.0f / files);
  FILING::tell(0.0f);
  ::before.store(Float(work.next) / files);
  FILING::Opening opening;
  opening.path = work.paths[work.next++];
  Tiles tiles = ::taken(opening);
  if (opening.answer == FILING::DONE) {
    const Size to = fitted(tiles.size, work.canvas);
    tiles = ::seated(::reduced(std::move(tiles), to), work.canvas, work.middle);
    work.images.push_back(
      {std::filesystem::path(opening.path).stem().string(), std::move(tiles)});
  } else if (work.answer == FILING::DONE) {
    work.answer = opening.answer;
  }
  return work.next == work.paths.size();
}

auto PHOTO::SESSION::PLACE::GET::done() -> Float {
  return ::before.load() + ::share.load() * ::READ * FILING::GET::opening();
}
