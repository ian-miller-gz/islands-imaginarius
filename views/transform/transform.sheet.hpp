// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "transform.hpp"

namespace PHOTO::VIEWS::TRANSFORM {

using TOOLS::HANDLES::Numbers;

enum Field { X, Y, W, LINKED, H, ANGLE, SKEW, READING, CANCEL, APPLY };

struct Part {
  Field field;
  double Numbers::*number;
};
constexpr Part PARTS[] = {{X, &Numbers::x},         {Y, &Numbers::y},
                          {W, &Numbers::w},         {H, &Numbers::h},
                          {ANGLE, &Numbers::angle}, {SKEW, &Numbers::skew}};

auto values() -> SHEET::Values;

void set(const SHEET::Values &values);

void renumber(const Box &box);

void dress();

}  // namespace PHOTO::VIEWS::TRANSFORM
