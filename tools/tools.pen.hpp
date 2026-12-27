// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../path.hpp"

namespace PHOTO::TOOLS::PEN {

using PATH::Path, PATH::Point, PATH::Seat;

enum Deed { NOTHING, BEGUN, ADDED, CLOSED, ENDED, RESUMED, SPLIT, PARTED, BENT };

struct Hand {
  Path path;
  Whole line = NONE;
  Vector<Seat> chosen;
  std::optional<Seat> held;
  PATH::Part part = PATH::NOTHING;
};

struct Chord {
  Flag shift = false, alt = false;
};

auto deed(const Hand &hand, Point at, double within, Chord chord) -> Deed;

auto pressed(Hand &hand, Point at, double within, Chord chord) -> Deed;

void pulled(Hand &hand, Point to, Chord chord);

void ended(Hand &hand);

auto shortened(Hand &hand) -> Flag;

auto placed(const Hand &hand, Point at, Chord chord) -> Point;

void took(Hand &hand, Path path);

}  // namespace PHOTO::TOOLS::PEN
