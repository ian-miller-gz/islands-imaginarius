// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.rule.hpp"

namespace PHOTO::PSD::EFFECTS {

struct Measure {
  STRING::Hot field = "", term = "", unit = "";
};

struct Effect {
  STRING::Hot recipe = "", term = "";
  STRING::Hot many = "";
  Vector<Measure> measures;
};

auto all() -> const Vector<Effect> &;

auto modes() -> const Vector<STRING::Hot> &;

constexpr STRING::Hot SIDES[] = {"OutF", "InsF", "CtrF"};
constexpr STRING::Hot LANES[] = {"Rd  ", "Grn ", "Bl  "};

auto coloured(const Numbers &numbers) -> Whole;

auto told(const Vector<PICTURE::Rule> &effects) -> Block;

struct Read {
  Vector<PICTURE::Rule> rules;
  Flag lost = false;
};
auto read(Body body) -> Read;

}  // namespace PHOTO::PSD::EFFECTS
