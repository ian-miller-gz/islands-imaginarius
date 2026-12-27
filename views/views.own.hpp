// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../sheet.hpp"

namespace PHOTO::VIEWS::OWN {

auto offer(const SHEET::Sheet &sheet) -> Flag;

auto values(STRING::Hot tool) -> const SHEET::Values &;

auto value(STRING::Hot tool, STRING::Hot field) -> Float;

void set(STRING::Hot tool, SHEET::Values values);

void set(STRING::Hot tool, STRING::Hot field, Float value);

struct Shape {
  Float spacing = 0, angle = 0, roundness = 100;
  auto operator==(const Shape &) const -> Flag = default;
};

auto shape(STRING::Hot tool) -> const Shape &;

void shape(STRING::Hot tool, const Shape &shape);

template <const SHEET::Sheet &OWNED>
struct Row {
  static auto got() -> SHEET::Values { return values(OWNED.name); }
  static void set(const SHEET::Values &given) { OWN::set(OWNED.name, given); }
};

void suit(Whole longest);

auto written() -> String;

void read(const String &text);

}  // namespace PHOTO::VIEWS::OWN
