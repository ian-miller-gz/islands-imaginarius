// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include "../keys.hpp"

namespace PHOTO::VIEWS::HEARING {

struct Struck {
  KEYS::Chord chord;
  Flag stands = false;
  Flag repeated = false;
  Whole letter = 0;
  Flag shifted = false;
};

void left(auto (*asked)()->INPUT::KEYS::Event);

auto struck(Flag free) -> Struck;

void met(const Struck &struck);

auto acted(const Struck &struck, std::string_view view) -> Flag;

auto held(const Struck &struck, std::string_view view) -> Flag;

auto gated(const Struck &struck) -> Flag;

auto silenced(const KEYS::Chord &chord) -> Flag;

auto view() -> STRING::Hot;

void tell(const KEYS::Row &row);

}  // namespace PHOTO::VIEWS::HEARING
