// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::EXPORT::DEFLATE {

struct Match {
  Whole length = 0, distance = 0;
};

struct Work {
  Vector<Byte> held;
  Whole start = 0;
  Whole at = 0;
  Vector<Word> newest, earlier;
  Match waiting;
  Flag known = false, ended = false;
  Vector<Word> marks;
  Vector<Byte> made;
  Whole bits = 0, count = 0;
  Whole low = 1, high = 0;
  Whole steps = 128;
  Whole least = 3;
};

auto begin() -> Work;

void feed(Work &work, const Vector<Byte> &bytes);

void end(Work &work);

auto ready(Work &work) -> Vector<Byte>;

struct Piece {
  Vector<Byte> bytes;
  Whole low = 1, high = 0, count = 0;
};

auto piece(const Vector<Byte> &raw, Flag last, Whole steps, Whole least = 3)
  -> Piece;

auto joined(const Piece &one, const Piece &two) -> Piece;

}  // namespace PHOTO::EXPORT::DEFLATE
