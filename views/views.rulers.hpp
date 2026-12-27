// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../picture.hpp"

namespace PHOTO::VIEWS::RULERS {

void show(Flag on);

void guide(Flag on);

void extras(Flag on);

constexpr Whole WIDEST = 4096, RESTING = 100;

void grid(Flag on);

void space(Whole pixels);

void land(
  Whole document, Vector<PICTURE::Guide> guides, const String &act);

void hint(Whole document, const PICTURE::Guide &guide, Whole besides);

namespace GET {

auto shown() -> Flag;

auto extras() -> Flag;

auto guides() -> Flag;

auto guiding() -> Flag;

auto grid() -> Flag;

auto spacing() -> Whole;

auto drawn(Whole document) -> Vector<PICTURE::Guide>;

}  // namespace GET

}  // namespace PHOTO::VIEWS::RULERS
