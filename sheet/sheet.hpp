// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <optional>
#include <string_view>

#include "../cartridge.hpp"

namespace PHOTO::SHEET {

enum Kind {
  NUMBER,
  TICK,
  CHOICE,
  MARKS,
  COLOUR,
  RAMP,
  CURVE,
  PAGES,
  BOARD,
  ACT,
  CELL
};

enum Role { NONE, SIZE, HARDNESS, OPACITY, FLOW };

struct Field {
  STRING::Hot id = "";
  Kind kind = NUMBER;
  Float least = 0, most = 100;
  Float resting = 0;
  Whole places = 0;
  Float bend = 1;
  Vector<STRING::Hot> words = {};
  Flag paged = false;
  Float deep = 0;
  Role role = NONE;
  Vector<Float> rests = {};
  Float reach = 0;
  STRING::Hot ground = "";
  Float full = 0;
  STRING::Hot unless = "";
  STRING::Hot needs = "";
};

struct Sheet {
  STRING::Hot name = "", title = "";
  Vector<Field> fields = {};
};

using Values = Vector<Float>;

auto rest(const Sheet &sheet) -> Values;

auto place(const Sheet &sheet, Whole field, Whole page, const Values &values)
  -> Whole;

auto held(const Sheet &sheet, Values values) -> Values;

auto pages(const Sheet &sheet) -> Whole;

auto opening(const Sheet &sheet) -> Whole;

auto find(const Sheet &sheet, std::string_view id) -> Whole;

auto told(
  const Sheet &sheet, const Values &values, std::string_view id, Whole page = 0)
  -> Float;

auto number(const Sheet &sheet, Role role) -> Whole;

auto written(const Field &field, Float value) -> String;

auto read(const Field &field, const String &text) -> std::optional<Float>;

}  // namespace PHOTO::SHEET
