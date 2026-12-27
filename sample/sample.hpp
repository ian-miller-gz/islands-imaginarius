// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../type.hpp"
#include "../work.hpp"

namespace PHOTO::SAMPLE {

constexpr PICTURE::Size SIZE = {2400, 1600};

struct Names {
  String sky, sun, hills, lake, trees, curves, hue, frame, glow, title, words;
};

auto face(const Vector<String> &folders) -> FONTS::Face;

auto picture(
  const Names &names, const FONTS::Face &face, PICTURE::Size size = SIZE,
  const WORK::Share &share = WORK::alone()) -> PICTURE::Picture;

}  // namespace PHOTO::SAMPLE
