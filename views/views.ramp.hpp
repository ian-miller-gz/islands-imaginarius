// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <optional>

#include <island/graphics/backend/passes.hpp>

#include "../recipe.hpp"
#include "raised/raised.hpp"

namespace PHOTO::VIEWS::RAMP {

constexpr STRING::Hot NAME = "ramp";
using RECIPE::STOPS::Ramp;

enum Whose { BOTH, FADING, OWN };

struct Ready {
  STRING::Hot name = "";
  Whose whose = OWN;
  Ramp ramp;
};

auto ready() -> const std::array<Ready, 8> &;

auto worn(Whose whose, const Ramp &own) -> Ramp;

auto written(const Ramp &ramp) -> String;
auto read(const String &text) -> Ramp;

struct Subject {
  RAISED::Control at = {};
  Ramp ramp;
  void (*take)(const Ramp &ramp, Flag set) = nullptr;
};

void raise(const Subject &subject);

void lay(
  const String &key, const Ramp &ramp, const GFX::Viewport &place,
  GFX::Pass &pass, const GFX::Viewport &seen = {});

namespace GET {

auto standing() -> Flag;

auto pulling() -> Flag;

auto whose(const Ramp &ramp) -> std::optional<Whose>;

}  // namespace GET

}  // namespace PHOTO::VIEWS::RAMP
