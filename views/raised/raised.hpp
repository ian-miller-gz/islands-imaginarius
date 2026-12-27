// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>

#include "../views.hearing.hpp"
#include "raised.seat.hpp"

namespace PHOTO::VIEWS::RAISED {

constexpr Float HEAD = 28.0f;

struct Control {
  STRING::Hot page = "", id = "";
};

enum Leaving { ESCAPE, BUTTON, OUTSIDE, REPLACED, CALLED };

struct Window {
  STRING::Hot name = "";
  STRING::Hot panel = "";
  STRING::Hot title = "";
  STRING::Hot first = "";
  STRING::Hot call = "";
  Seat seat = BESIDE;
  auto (*within)(GUI::Position at) -> Flag = nullptr;
  auto (*hear)(const KEYS::Chord &struck, Flag repeated)
    -> HEARING::Answer = nullptr;
  Flag lets = false;
  Flag holds = false;
  void (*opened)() = nullptr;
  void (*turn)() = nullptr;
  auto (*reaches)(GUI::Position at) -> Flag = nullptr;
  void (*under)(GFX::Pass &pass, const GFX::Viewport &inside) = nullptr;
  auto (*leaving)(Leaving how) -> Flag = nullptr;
  STRING::Hot cancel = "";
  STRING::Hot act = "";
};

auto summons(std::string_view act) -> Flag;

auto offer(const Window &window) -> Flag;

void raise(STRING::Hot name, const Control &at);

void lower();

void lower(STRING::Hot name);

void title(STRING::Hot id);

void rest(STRING::Hot page, STRING::Hot panel);

namespace GET {

auto standing() -> STRING::Hot;

auto stands(std::string_view name) -> Flag;

auto at() -> const Control &;

auto page() -> GUI::Handle;

auto inside() -> GFX::Viewport;

}  // namespace GET

}  // namespace PHOTO::VIEWS::RAISED
