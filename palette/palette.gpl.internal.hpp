// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"
#include "../cartridge.hpp"

namespace PHOTO::PALETTE::GPL {

constexpr STRING::Hot FIRST = "GIMP Palette", NAME = "Name:";
constexpr STRING::Hot REMARK = "#", STATED = "#Palette Name:";
constexpr STRING::Hot COLUMNS = "Columns:", CHANNELS = "Channels:";

auto named(const String &line) -> Whole;

}  // namespace PHOTO::PALETTE::GPL
