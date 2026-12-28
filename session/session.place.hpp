// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "session.file.hpp"

namespace PHOTO::SESSION::PLACE {

constexpr STRING::Hot ACT = "act.place";

struct Placed {
  Whole document = 0;
  Whole layers = 0;
  FILING::Answer answer = FILING::DONE;
  Flag full = false;
};

struct Image {
  String name;
  PICTURE::Tiles tiles;
};

void ask(Whole document, const Vector<String> &paths, PICTURE::Cell middle);

auto fitted(PICTURE::Size image, PICTURE::Size canvas) -> PICTURE::Size;

auto corner(PICTURE::Size image, PICTURE::Size canvas, PICTURE::Cell middle)
  -> PICTURE::Cell;

auto edited(const PICTURE::Picture &picture, const Vector<Image> &images)
  -> PICTURE::Edit;

void turn(auto (*idle)(Whole document)->Flag);

namespace GET {

auto landed() -> const Vector<Placed> &;

auto working() -> Whole;

auto waiting() -> Flag;

auto done() -> Float;

}  // namespace GET

}  // namespace PHOTO::SESSION::PLACE
