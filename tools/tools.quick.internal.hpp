// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.quick.hpp"

namespace PHOTO::TOOLS::QUICK {

using Reader = PICTURE::SEARCH::Reader;

constexpr Whole BINS = 16;
constexpr Whole CLEAR = BINS * BINS * BINS;
constexpr Whole GRADES = 24;

enum Lie : Byte { CORE = 1, TIP = 2, HELD = 4, FAR = 8 };

struct Field {
  PICTURE::Window window;
  Whole wide = 0, high = 0;
  Float tip = 0;
  Vector<PICTURE::Colour> colours;
  Vector<PICTURE::Colour> calm;
  Vector<Byte> lies;
  Vector<Float> likes;
  Vector<Float> broad;
  Vector<Float> costs;
  Vector<Byte> found;
};

constexpr Whole LONGEST = 640;

auto field(
  const Stroke &stroke, Whole level, PICTURE::Size size,
  const PICTURE::Selection &standing, const WORK::Share &share) -> Field;

void tell(
  Field &field, const Vector<PICTURE::Spot> &spots, Float firm,
  const WORK::Share &share);

auto read(
  Field &field, const Reader &reader, PICTURE::Size size,
  const WORK::Share &share) -> Flag;

auto hued(PICTURE::Colour one) -> Whole;

auto grained(const Field &field) -> Vector<Byte>;

void evened(Vector<Float> &row, Whole step);

void broaden(Field &field);

void weigh(Field &field, Flag taken);

void calm(Field &field);

void grow(Field &field, Flag taken);

void part(Field &field);

void mend(Field &field);

auto refined(
  const PICTURE::Mask &coarse, PICTURE::Size size, const Reader &reader,
  const WORK::Share &share) -> PICTURE::Mask;

inline auto apart(PICTURE::Colour one, PICTURE::Colour other) -> int {
  constexpr int HALF = 128, FULL = PALETTE::WHOLE;
  const Flag clear = one.alpha < HALF;
  if (clear || other.alpha < HALF)
    return clear == (other.alpha < HALF) ? 0 : FULL;
  const int red = std::abs(one.red - other.red);
  const int green = std::abs(one.green - other.green);
  const int blue = std::abs(one.blue - other.blue);
  return std::max(red, std::max(green, blue));
}

}  // namespace PHOTO::TOOLS::QUICK
