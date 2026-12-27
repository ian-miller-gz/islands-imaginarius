// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::SESSION::BLANK {

constexpr Float FINEST = 1200.0f;

enum Ground { WHITE, CLEAR, BACK };

struct Blank {
  PICTURE::Size size = {1920, 1080};
  Float dots = 72.0f;
  Ground ground = WHITE;
};

struct Preset {
  STRING::Hot id = "";
  PICTURE::Size size;
  Float dots = 72.0f;
};

auto presets() -> const Vector<Preset> &;

auto made(const Blank &blank, PICTURE::Colour back) -> PICTURE::Picture;

void keep(const Blank &blank);

void size(PICTURE::Size size);

namespace GET {

auto blank() -> const Blank &;

auto size() -> PICTURE::Size;

}  // namespace GET

}  // namespace PHOTO::SESSION::BLANK
