// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"
#include "../picture.hpp"

namespace PHOTO::VIEWPORT {

struct Point {
  Float x = 0.0f, y = 0.0f;
  auto operator==(const Point &) const -> Flag = default;
};

struct Span {
  Float w = 0.0f, h = 0.0f;
};

using Size = PICTURE::Size;
using Cell = PICTURE::Cell;

struct Window {
  Point from, to;
};

constexpr Float LEAST = 0.01f, MOST = 64.0f;

constexpr Float STEPS[] = {
  0.01f,  0.02f,       0.03f, 0.04f,       0.05f, 0.0625f,     0.08333333f,
  0.125f, 0.16666667f, 0.25f, 0.33333333f, 0.5f,  0.66666667f, 1.0f,
  2.0f,   3.0f,        4.0f,  5.0f,        6.0f,  7.0f,        8.0f,
  12.0f,  16.0f,       32.0f, 64.0f};

struct Stand {
  Float scale = 0.0f;
  Point middle;
  Flag fitted = true;
  Flag grown = false;
  auto operator==(const Stand &) const -> Flag = default;
};

auto held(Float scale) -> Float;

auto stepped(Float scale, Integer turns) -> Float;

auto turned(Float scale, Float notches) -> Float;

constexpr Float NOTCH = 48.0f;

auto fit(Size picture, Span screen, Flag grown) -> Float;

auto fill(Size picture, Span screen) -> Float;

auto level(Float scale) -> Whole;

auto pan(const Stand &stand, Span screen) -> Point;

auto middle(Point pan, Span screen, Float scale) -> Point;

auto about(const Stand &stand, Point at, Float scale) -> Stand;

auto settled(Point pan, Point corner, Float scale) -> Point;

auto walled(Point middle, Size picture) -> Point;

auto cell(Point at) -> Cell;

auto inside(Cell cell, Size picture) -> Flag;

auto whole(const Window &window, Size picture) -> PICTURE::Window;

}  // namespace PHOTO::VIEWPORT
