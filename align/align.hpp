// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../picture.hpp"
#include "../work.hpp"

namespace PHOTO::ALIGN {

enum Edge { LEFT, CENTRE, RIGHT, TOP, MIDDLE, BOTTOM };
enum Axis { ACROSS, DOWN };

struct Box {
  Whole layer = 0;
  PICTURE::Window window;
  Flag held = false;
};

struct Shift {
  Whole layer = 0;
  PICTURE::Cell by;
};

auto drawn(const PICTURE::Tiles &tiles, const WORK::Share &share)
  -> PICTURE::Window;

auto box(const PICTURE::Layer &layer, const WORK::Share &share)
  -> PICTURE::Window;

auto empty(const PICTURE::Window &window) -> Flag;

auto joined(const PICTURE::Window &one, const PICTURE::Window &other)
  -> PICTURE::Window;

using Boxed = std::function<PICTURE::Window(const PICTURE::Layer &layer)>;

auto boxes(
  const PICTURE::Picture &picture, const Vector<Whole> &layers,
  const Boxed &boxed) -> Vector<Box>;

auto frame(const PICTURE::Picture &picture, const Vector<Box> &boxes)
  -> PICTURE::Window;

auto aligned(
  const Vector<Box> &boxes, const PICTURE::Window &frame, Edge edge)
  -> Vector<Shift>;

auto distributed(const Vector<Box> &boxes, Axis axis) -> Vector<Shift>;

auto shifted(
  const PICTURE::Picture &picture, const Vector<Shift> &shifts,
  const String &act, const WORK::Share &share) -> PICTURE::Edit;

}  // namespace PHOTO::ALIGN
