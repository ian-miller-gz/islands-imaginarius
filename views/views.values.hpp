// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>

#include "../sheet.hpp"

namespace PHOTO::VIEWS::VALUES {

enum Told { STILL, PULLED, SET };

struct Standing {
  SHEET::Values values;
  Whole page = 0;
  Whole acted = NONE;
};

auto turn(STRING::Hot page, const SHEET::Sheet &sheet, Standing &standing)
  -> Told;

auto shown(
  const SHEET::Sheet &sheet, const SHEET::Field &field, Float value) -> String;

auto peek(STRING::Hot page, const SHEET::Sheet &sheet, Standing &standing)
  -> Flag;

void loosen(STRING::Hot page, const SHEET::Sheet &sheet);

struct Board {
  STRING::Hot name = "";
  auto (*turn)(STRING::Hot page, STRING::Hot id, Standing &standing)
    -> Told = nullptr;
  void (*lay)(
    GFX::Pass &pass, const GFX::Viewport &place,
    const Standing &standing) = nullptr;
};

auto offer(const Board &board) -> Flag;

void lay(
  GFX::Pass &pass, STRING::Hot page, const SHEET::Sheet &sheet,
  const Standing &standing, const GFX::Viewport &room = {});

auto kept(const String &id) -> STRING::Hot;

auto modes() -> const Vector<STRING::Hot> &;

namespace GET {

auto escaped(STRING::Hot page) -> Flag;

auto entered(STRING::Hot page) -> Flag;

auto board(const SHEET::Sheet &sheet, Whole field) -> const Board *;

auto laying() -> STRING::Hot;

auto seen(const GFX::Viewport &place) -> GFX::Viewport;

}  // namespace GET

}  // namespace PHOTO::VIEWS::VALUES
