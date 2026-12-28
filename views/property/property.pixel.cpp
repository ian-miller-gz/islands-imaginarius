// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../session.hpp"
#include "../../text.hpp"
#include "../views.transform.hpp"
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;

struct Boxed {
  Tiles tiles;
  std::shared_ptr<const Beyond> beyond;
  Window box;
};
Boxed boxed;

auto aimed(const Picture &picture) -> const Layer & {
  return PICTURE::layer(picture, picture.aimed);
}

auto headed(const Picture &picture) -> PROPERTY::Head {
  const Layer &layer = ::aimed(picture);
  return {
    layer.facts.name, layer.form == GROUP  ? "mark.folder"
                      : layer.form == TYPE ? "mark.type"
                                           : ""};
}

auto held(const Picture &picture) -> String {
  const auto [from, count] = TREE::span(picture, picture.aimed);
  if (count == 2) return VIEWS::TEXT::said("property.single");
  return PHOTO::TEXT::fill("property.count", {std::to_string(count - 1)});
}

auto measured(const Picture &picture) -> const Window & {
  const Layer &layer = ::aimed(picture);
  if (
    ::boxed.tiles.table != layer.tiles.table ||
    ::boxed.tiles.size != picture.size || ::boxed.beyond != layer.beyond)
    ::boxed = {layer.tiles, layer.beyond, BEYOND::drawn(layer)};
  return ::boxed.box;
}

auto turned() -> String {
  const TOOLS::HANDLES::Box box = VIEWS::TRANSFORM::GET::box();
  const auto [west, east] =
    std::ranges::minmax(box.corners, {}, &PICTURE::Spot::x);
  const auto [north, south] =
    std::ranges::minmax(box.corners, {}, &PICTURE::Spot::y);
  const auto told = [](double value) {
    return std::to_string(std::llround(value));
  };
  return PHOTO::TEXT::fill(
    "property.place", {told(east.x - west.x), told(south.y - north.y),
                       told(west.x), told(north.y)});
}

auto placed(const Picture &picture) -> String {
  if (VIEWS::TRANSFORM::GET::standing(SESSION::DOCUMENTS::GET::front()))
    return ::turned();
  const auto &[from, to] = ::measured(picture);
  if (to.x <= from.x) return PHOTO::TEXT::get("property.empty");
  return PHOTO::TEXT::fill(
    "property.place",
    {std::to_string(to.x - from.x), std::to_string(to.y - from.y),
     std::to_string(from.x), std::to_string(from.y)});
}

const Flag filed =
  PROPERTY::offer(
    PROPERTY::Case{
      .name = "group",
      .rank = 90,
      .suits =
        [](const Picture &picture) { return ::aimed(picture).form == GROUP; },
      .head = ::headed,
      .said = ::held}) &&
  PROPERTY::offer(
    PROPERTY::Case{
      .name = "pixels",
      .rank = 91,
      .suits = [](const Picture &) { return true; },
      .head = ::headed,
      .said = ::placed});

}  // namespace
