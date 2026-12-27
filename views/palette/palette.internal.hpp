// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"
#include "../views.palette.cell.hpp"

namespace PHOTO::VIEWS::PALETTE {

constexpr STRING::Hot MORE = "swatches.more";

auto shown() -> const PHOTO::PALETTE::Palette &;

auto part(GUI::Handle page, const String &id) -> Whole;

void choose(Whole document, Whole swatch, Place hand = FIRST);

void reveal(Whole document, Whole swatch);

void presses();

auto lifted() -> Whole;

auto carries() -> Flag;

void buttons();

void add(Whole document);

void remove(Whole document);

void fetch();
void send();

void files();

void rows();

void dress();

}  // namespace PHOTO::VIEWS::PALETTE
