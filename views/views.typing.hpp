// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/input.hpp>

#include "../cartridge.hpp"

namespace PHOTO::VIEWS::TYPING {

auto open(Whole document, Whole layer) -> Flag;

auto hear(const INPUT::KEYS::Event &event) -> Flag;

void end(Flag kept);

void seek();

void close();

namespace GET {

auto document() -> Whole;

auto said() -> String;

}  // namespace GET

}  // namespace PHOTO::VIEWS::TYPING
