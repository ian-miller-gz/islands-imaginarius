// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cstdint>

#include "../palette.hpp"
#include "recipe.pixel.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;

constexpr Float FULL = 255.0f;
using Plane = std::array<Float, RECIPE::PIXEL::COUNT>;

struct Map {
  std::array<std::array<Float, 257>, 3> channels{};
  std::array<Float, 8 * 8> grain{};
  Flag grained = false;
};

struct Read {
  std::array<std::int32_t, RECIPE::PIXEL::COUNT> at;
  Plane part, more{};
};

[[gnu::flatten]] void looked(const PICTURE::Strip &strip, Read &read) {
  for (Whole at = 0; at < RECIPE::PIXEL::COUNT; ++at) {
    const Float light =
      RECIPE::PIXEL::light({strip.red[at], strip.green[at], strip.blue[at]});
    const Float along = std::clamp(light, 0.0f, 1.0f) * ::FULL;
    read.at[at] = std::int32_t(along);
    read.part[at] = along - Float(read.at[at]);
  }
}

void grained(const Map &map, PICTURE::Cell from, Read &read) {
  for (Whole at = 0; at < RECIPE::PIXEL::COUNT; ++at) {
    const Whole x = (Whole(from.x) + at % PICTURE::SIDE) % 8;
    const Whole y = (Whole(from.y) + at / PICTURE::SIDE) % 8;
    read.more[at] = map.grain[y * 8 + x];
  }
}

void laid(const Map &map, PICTURE::Strip &strip) {
  Read read;
  ::looked(strip, read);
  if (map.grained) ::grained(map, strip.from, read);
  Plane *planes[] = {&strip.red, &strip.green, &strip.blue};
  for (Whole channel = 0; channel < map.channels.size(); ++channel) {
    const auto &table = map.channels[channel];
    Plane &plane = *planes[channel];
    for (Whole at = 0; at < RECIPE::PIXEL::COUNT; ++at) {
      const Float from = table[read.at[at]], to = table[read.at[at] + 1];
      plane[at] = from + (to - from) * read.part[at];
    }
    for (Whole at = 0; at < RECIPE::PIXEL::COUNT; ++at)
      plane[at] = std::clamp(plane[at] + read.more[at], 0.0f, 1.0f);
  }
}

auto mapped(const PICTURE::Recipe &recipe) -> Map {
  const auto colours =
    RECIPE::STOPS::colours(RECIPE::READ::ramp(recipe, "colours"));
  const Flag back = RECIPE::READ::ticked(recipe, "reverse");
  Map map{.grained = RECIPE::READ::ticked(recipe, "dither")};
  for (Whole at = 0; at < colours.size(); ++at) {
    const auto &one = colours[back ? 255 - std::min<Whole>(at, 255) : at];
    map.channels[0][at] = one.red;
    map.channels[1][at] = one.green;
    map.channels[2][at] = one.blue;
  }
  return map;
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  using PALETTE::BAYER::rank;
  Map map = ::mapped(recipe);
  for (Whole at = 0; at < map.grain.size(); ++at)
    map.grain[at] =
      ((Float(rank(8, at % 8, at / 8)) + 0.5f) / 64.0f - 0.5f) / ::FULL;
  return [map](PICTURE::Strip &strip) { ::laid(map, strip); };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "gradientmap",
      .title = "gradientmap.title",
      .fields =
        {{.id = "colours", .kind = SHEET::RAMP},
         {.id = "reverse", .kind = SHEET::TICK, .most = 1},
         {.id = "dither", .kind = SHEET::TICK, .most = 1}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 240,
   .point = ::point});

}  // namespace
