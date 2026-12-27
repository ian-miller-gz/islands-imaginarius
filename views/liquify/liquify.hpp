// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <optional>

#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::LIQUIFY {

namespace NETS = TOOLS::LIQUIFY;

constexpr STRING::Hot NAME = "liquify", ACT = "act.liquify";

struct Given {
  Whole level = NONE, version = 0;
};

struct Act {
  Whole document = 0;
  Flag opened = false;
  NETS::Act net;
  std::array<std::optional<NETS::Look>, COMPOSITE::HALVES + 1> looks;
  std::array<Given, SPLIT::REGIONS> given;
};

auto act() -> Act &;

void clear();

void show();

enum Field { WAY, SIZE, DENSITY, PRESSURE, RESTORE, CANCEL, APPLY };

auto options() -> const ROSTER::Tool &;

auto tip(Flag back) -> NETS::Tip;

void restore();

auto leave() -> Flag;

void answered();

}  // namespace PHOTO::VIEWS::LIQUIFY
