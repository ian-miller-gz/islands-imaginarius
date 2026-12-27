// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot SHADER = "canvas";
constexpr Float CHECKERED = 1.0f, PIXELLED = 2.0f, CELLED = 4.0f;

struct Block {
  Float left, top, scale, square;
  SURFACE::Rectangle checker;
  Float w, h, level, flags;
  std::array<Float, 4> grid;
  Float faint, strong, spare[2];
  GFX::Color light, dark;
  SURFACE::Lie lie;
};

auto flags(const SURFACE::Look &look) -> Float {
  return (look.checkered ? ::CHECKERED : 0.0f) +
         (look.grid.pixels ? ::PIXELLED : 0.0f) +
         (look.grid.cells ? ::CELLED : 0.0f);
}

auto checker(const SURFACE::Look &look, PICTURE::Size size)
  -> SURFACE::Rectangle {
  if (look.checker.w > 0.0f && look.checker.h > 0.0f) return look.checker;
  return {
    look.left, look.top, Float(size.w) * look.scale,
    Float(size.h) * look.scale};
}

auto placed(
  const SURFACE::Screen &screen, PICTURE::Size size, const SURFACE::Look &look)
  -> Block {
  Block block{};
  block.left = look.left;
  block.top = look.top;
  block.scale = look.scale;
  block.square = std::max(look.square, 1.0f);
  block.checker = ::checker(look, size);
  block.w = Float(size.w);
  block.h = Float(size.h);
  block.level = Float(screen.level);
  block.flags = ::flags(look);
  block.grid = {look.grid.w, look.grid.h, look.grid.x, look.grid.y};
  block.faint = look.grid.faint;
  block.strong = look.grid.strong;
  block.lie = look.lie;
  return block;
}

}  // namespace

void PHOTO::VIEWS::SURFACE::draw(
  const Screen &screen, PICTURE::Size size, const Look &look, GFX::Pass &pass) {
  const auto &[light, dark] = TEXTURE::GET::greys();
  const auto &[x, y, w, h] = look.crop;
  ::Block block = ::placed(screen, size, look);
  block.light = light;
  block.dark = dark;
  TEXTURE::lay(
    {.shader = ::SHADER, .texture = screen.texture, .crop = {x, y, w, h}},
    GFX::pack(block), pass);
}
