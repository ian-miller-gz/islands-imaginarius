// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../picture.hpp"

namespace PHOTO::TOOLS::SELECT {

enum Join { NEW, ADD, SUBTRACT, INTERSECT };

struct Box {
  Integer x = 0, y = 0;
  Whole w = 1, h = 1;
  auto operator==(const Box &) const -> Flag = default;
};

enum Style { NORMAL, RATIO, FIXED };

struct Rule {
  Style style = NORMAL;
  Flag square = false;
  Flag centred = false;
  Float wide = 1.0f, high = 1.0f;
};

struct Path {
  Vector<PICTURE::Cell> cells;
  Vector<PICTURE::Spot> spots;
};

auto held(PICTURE::Cell cell, PICTURE::Size picture) -> PICTURE::Cell;

auto box(PICTURE::Cell from, PICTURE::Cell to, const Rule &rule) -> Box;

auto box(const Path &path) -> Box;

auto along(Path &path, PICTURE::Cell to) -> Whole;

void went(Path &path, PICTURE::Spot to);

void carry(Path &path, PICTURE::Cell by);

auto closed(const Path &path) -> Vector<PICTURE::Cell>;

auto traced(const Path &path, PICTURE::Size size) -> PICTURE::Mask;

auto rectangle(const Box &box, PICTURE::Size size) -> PICTURE::Mask;

auto ellipse(const Box &box, PICTURE::Size size) -> PICTURE::Mask;

auto joined(const PICTURE::Mask &standing, const PICTURE::Mask &made, Join join)
  -> PICTURE::Mask;

auto joined(
  const PICTURE::Cover &standing, const PICTURE::Cover &made, Join join)
  -> PICTURE::Cover;

auto rest(const PICTURE::Mask &standing, PICTURE::Size size) -> PICTURE::Mask;

constexpr Whole BYTES = PICTURE::SIDE / 8;

using Packed = std::array<Byte, PICTURE::SIDE * BYTES>;

auto packed(const PICTURE::Mask &mask, Whole tile) -> Packed;

auto changed(const PICTURE::Mask &before, const PICTURE::Mask &after)
  -> Vector<Whole>;

}  // namespace PHOTO::TOOLS::SELECT
