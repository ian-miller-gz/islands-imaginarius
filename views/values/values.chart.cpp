// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.chart.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

#include <island/gui/nga.hpp>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RECIPE::CHART::Image;

constexpr STRING::Hot PAGE = "photo";
constexpr Float FULL = 255.0f;
constexpr Whole PRIME = 1099511628211;

struct Drawing {
  Whole plate = 0, stamp = 0, theme = NONE;
  PICTURE::Size size;
};

Map<String, Drawing> drawings;

auto bytes(const Image &image) -> Vector<Byte> {
  Vector<Byte> rows;
  rows.reserve(image.pixels.size() * 4);
  for (const auto &[red, green, blue, alpha] : image.pixels)
    for (const auto part : {red, green, blue, alpha})
      rows.push_back(Byte(part));
  return rows;
}

void sized(Drawing &one, PICTURE::Size size) {
  if (one.plate != 0 && one.size == size) return;
  if (one.plate != 0) PLATE::destroy(one.plate);
  one = {.plate = PLATE::create(size), .size = size};
}

}  // namespace

void PHOTO::VIEWS::VALUES::CHART::lay(
  GFX::Pass &pass, const GFX::Viewport &place, STRING::Hot name, Whole stamp,
  const Paint &paint) {
  const SURFACE::Rectangle to{
    std::round(place.x), std::round(place.y), std::round(place.w),
    std::round(place.h)};
  const auto [x, y, w, h] = GET::seen({to.x, to.y, to.w, to.h});
  if (w < 1.0f || h < 1.0f) return;
  Drawing &one = ::drawings[String(GET::laying()) + "." + name];
  ::sized(one, {Whole(to.w), Whole(to.h)});
  if (const Whole theme = FACE::GET::turns();
      one.stamp != stamp || one.theme != theme) {
    Image image = RECIPE::CHART::image(one.size);
    paint(image, ROOM::placed({0.0f, 0.0f, 1.0f, 1.0f}).w);
    PLATE::write(one.plate, {0, 0}, one.size, ::bytes(image));
    one.stamp = stamp;
    one.theme = theme;
  }
  PLATE::lay(
    one.plate, {.from = {0, 0, to.w, to.h}, .to = to, .crop = {x, y, w, h}},
    pass);
}

auto PHOTO::VIEWS::VALUES::CHART::hand(STRING::Hot page, STRING::Hot board)
  -> Hand {
  const GUI::Handle document = FACE::GET::page(page);
  const auto [w, h] = GUI::GET::extent(document, board);
  GUI::NGA::set(document, board, GUI::NGA::Bounds{0.0f, w, 0.0f, h});
  const GUI::NGA::Ask press = GUI::NGA::GET::pressed(document, board);
  const GUI::NGA::Ask stroke = GUI::NGA::GET::stroked(document, board);
  const GUI::NGA::Ask lift = GUI::NGA::GET::lifted(document, board);
  const GUI::NGA::Ask &last = lift.asked ? lift : stroke.asked ? stroke : press;
  return {last.x,    last.y, w, h, press.asked, last.asked && !lift.asked,
          lift.asked};
}

auto PHOTO::VIEWS::VALUES::CHART::ink(STRING::Hot style) -> PICTURE::Colour {
  const GFX::Color one = GUI::GET::style(FACE::GET::page(::PAGE), style).color;
  const auto byte = [](Float part) {
    return PICTURE::Channel(
      std::llround(std::clamp(part, 0.0f, 1.0f) * ::FULL));
  };
  return {byte(one.r), byte(one.g), byte(one.b), byte(one.a)};
}

auto PHOTO::VIEWS::VALUES::CHART::stamp(
  Whole turn, Whole page, const SHEET::Values &values) -> Whole {
  Whole made = (turn * ::PRIME ^ page) * ::PRIME;
  for (const Float one : values)
    made = (made ^ std::bit_cast<std::uint32_t>(one)) * ::PRIME;
  return made;
}
