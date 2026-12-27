// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.stack.hpp"

namespace PHOTO::PICTURE::STACK {

auto added(const Picture &picture, const Layer &layer) -> Edit;

auto removed(const Picture &picture, Whole layer) -> Edit;

auto removed(const Picture &picture, const Vector<Whole> &layers, Flag members)
  -> Edit;

auto moved(const Picture &picture, Whole layer, Whole row) -> Edit;

auto moved(const Picture &picture, Whole layer, Whole row, Whole group) -> Edit;

auto carried(
  const Picture &picture, const Vector<Whole> &layers, Whole row, Whole group)
  -> Edit;

auto into(const Picture &picture, const Vector<Whole> &layers, Whole group)
  -> Edit;

enum Way { FRONT, FORWARD, BACKWARD, BACK };
auto arranged(const Picture &picture, const Vector<Whole> &layers, Way way)
  -> Edit;

auto lent(const Picture &picture, Whole layer, Whole gap) -> Edit;

auto doubled(const Picture &picture, Whole layer) -> Edit;

auto twins(const Picture &picture, const Vector<Whole> &layers) -> Edit;

auto grouped(const Picture &picture, const Vector<Whole> &layers) -> Edit;

auto ungrouped(const Picture &picture, Whole group) -> Edit;

auto clipped(const Picture &picture, const Vector<Whole> &layers, Flag on)
  -> Edit;
auto clipped(const Picture &picture, Whole layer, Flag on) -> Edit;

auto clippable(const Picture &picture, Whole layer) -> Flag;

}  // namespace PHOTO::PICTURE::STACK
