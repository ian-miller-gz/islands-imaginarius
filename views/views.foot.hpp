// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"

namespace PHOTO::VIEWS::FOOT {

enum Reading { PLACE, COLOUR, SIZE, PULL };

enum Rank { LINE, TOLD, WORKING, ALARM };

void say(Reading reading, const String &text);

auto written(PALETTE::Colour colour) -> String;

void note(Rank rank, const String &id, const Vector<String> &parts = {});

void lower(Rank rank);

void sized(void (*raise)());

namespace GET {

auto note() -> const String &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::FOOT
