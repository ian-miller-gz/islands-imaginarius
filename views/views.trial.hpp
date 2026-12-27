// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../bake.hpp"

namespace PHOTO::VIEWS::TRIAL {

enum Answer { OPEN, WAIT, REFUSED };

auto open(Whole document, STRING::Hot whose, Flag drawn = true) -> Answer;

void show(PICTURE::Picture picture);

void show(Whole region, PICTURE::Picture picture);

void show(const BAKE::Want &want);

void rest();

void land(PICTURE::Kind kind, const String &act);

auto drop() -> Flag;

void close();

namespace GET {

auto standing() -> Flag;

auto whose() -> STRING::Hot;

auto document() -> Whole;

auto landing() -> Flag;

auto before() -> const PICTURE::Picture &;

auto shown(Whole region) -> const PICTURE::Picture &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::TRIAL
