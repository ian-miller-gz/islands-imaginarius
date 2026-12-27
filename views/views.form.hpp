// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../sheet.hpp"
#include "raised/raised.hpp"
#include "views.values.hpp"

namespace PHOTO::VIEWS::FORM {

enum Use { ADJUSTMENT, FILTER, EDIT };

struct Form {
  SHEET::Sheet sheet = {};
  Use use = EDIT;
  STRING::Hot menu = "";
  Whole rank = 0;
  STRING::Hot key = "";
  auto (*able)() -> Flag = nullptr;
  auto (*open)() -> Flag = nullptr;
  auto (*begins)(const SHEET::Sheet &sheet, Flag fresh)
    -> SHEET::Values = nullptr;
  void (*tried)(const SHEET::Values &values) = nullptr;
  void (*rest)() = nullptr;
  void (*land)(const SHEET::Values &values) = nullptr;
  void (*drop)() = nullptr;
  Flag picks = false;
};

constexpr STRING::Hot NAME = "form";

auto offer(const Form &form) -> Flag;

struct Press {
  STRING::Hot form = "", field = "";
  void (*act)(VALUES::Standing &standing) = nullptr;
};

auto offer(const Press &press) -> Flag;

void raise(const String &name, const RAISED::Control &at);

void raise(const String &name);

auto filled(const SHEET::Sheet &sheet, SHEET::Values values = {})
  -> SHEET::Values;

auto apply(PICTURE::Rule rule, const String &act) -> Flag;

void repeat();

struct Last {
  String name;
  SHEET::Values values;
};

namespace GET {

auto standing() -> STRING::Hot;

auto picks() -> Flag;

auto last() -> const Last &;

auto applying() -> Flag;

auto took() -> Float;

}  // namespace GET
}  // namespace PHOTO::VIEWS::FORM
