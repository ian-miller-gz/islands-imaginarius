// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"

namespace PHOTO::VIEWS::OPTIONS {

constexpr STRING::Hot GROUND = "options.ground";

struct Head {
  String mark;
  String name;
  Flag tipped = false;
};

auto from(const Head &head) -> Float;

auto page(const Head &head, const String &line) -> String;

}  // namespace PHOTO::VIEWS::OPTIONS
