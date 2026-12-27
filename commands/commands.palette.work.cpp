// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "palette", DRAWN = "palette drawn <side> <layers>";
constexpr Whole WIDE = 2, DEEP = 3, COUNT = 4;

auto tiled(Size size, Whole seed) -> Tiles {
  Vector<Patch> patches;
  for (Whole at = 0; at < tiles(size); ++at) {
    Pixels pixels;
    Channel shade = Channel(at + seed);
    for (Colour &pixel : pixels)
      pixel = {
        shade += Channel(at % SIDE * 2 + 1), 0, 0, PHOTO::PALETTE::WHOLE};
    patches.push_back({at, tile(pixels)});
  }
  return with({size, nullptr}, patches);
}

void drawn(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::DRAWN);
  const Whole side = STRING::number<Whole>(said[::WIDE], 0);
  const Whole layers = STRING::number<Whole>(said[::DEEP], 0);
  if (side == 0 || side > MOST || side % SIDE != 0 || layers == 0)
    return COMMANDS::refused(session, ::DRAWN);
  Picture picture = create({side, side});
  picture.layers.clear();
  for (Whole number = 1; number <= layers; ++number)
    picture.layers.push_back({number, {}, ::tiled(picture.size, number)});
  picture.next = layers + 1;
  DOCUMENTS::open(std::move(picture), {});
}

const Flag offered = COMMANDS::offer({::NAME, "drawn", ::DRAWN, ::drawn});

}  // namespace
