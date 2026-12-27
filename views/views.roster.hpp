// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../keys.hpp"
#include "../sheet.hpp"
#include "../tools.hpp"

namespace PHOTO::VIEWS::ROSTER {

struct Tip {
  Whole size = 0;
  Flag round = true, inked = false;
};

struct Tool {
  STRING::Hot name = "";
  STRING::Hot page = "";
  KEYS::Row key;
  auto (*tip)() -> Tip = nullptr;
  Flag tipped = false;
  Flag picks = false;
  Whole slot = NONE;
  Whole rank = 0;
  STRING::Hot mark = "";
  void (*twice)() = nullptr;
  const SHEET::Sheet *options = nullptr;
  auto (*got)() -> SHEET::Values = nullptr;
  void (*set)(const SHEET::Values &values) = nullptr;
  void (*act)(Whole field) = nullptr;
};

struct Hearer {
  STRING::Hot name = "";
  void (*turned)(STRING::Hot from, STRING::Hot to) = nullptr;
};

auto offer(const Tool &tool) -> Flag;

auto offer(const Hearer &hearer) -> Flag;

void take(STRING::Hot name);

void lend(const Tool *act);

namespace GET {

auto options() -> const Tool &;

auto lent() -> Flag;

auto hand() -> const Tool &;

auto tools() -> const Vector<Tool> &;

auto seats() -> Vector<PHOTO::TOOLS::SLOTS::Seat>;

auto act() -> String;

auto place() -> Whole;

}  // namespace GET

}  // namespace PHOTO::VIEWS::ROSTER
