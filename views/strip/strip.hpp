// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::STRIP {

constexpr STRING::Hot PAGE = "strip", GROUND = "strip.ground";

auto button(Whole slot) -> String;

auto slot(const String &id) -> Whole;

void press(GUI::Handle page);

namespace GROUP {

void raise(Whole slot);

auto stands() -> Flag;

auto row(GUI::Position at) -> Whole;

void choose(Whole row);

}  // namespace GROUP

void dress(GUI::Handle page);

auto hint(const ROSTER::Tool &tool, Flag more) -> String;

void style(GUI::Handle page, const String &id, Flag hand, Flag idle);

void colours(GUI::Handle page);

void quick(GUI::Handle page);

}  // namespace PHOTO::VIEWS::STRIP
