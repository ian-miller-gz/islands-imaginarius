// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.text.hpp"

namespace PHOTO::PATH {

struct Reading {
  const char *at = nullptr, *end = nullptr;
  Path path;
  Whole knots = 0;
  Flag open = false;
};

void skip(Reading &reading);

auto taken(Reading &reading, char letter) -> Flag;

}  // namespace PHOTO::PATH
