// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.hpp"

namespace PHOTO::SHEET {

using Text = std::function<String(const String &id)>;

struct Frame {
  Float wide = 240;
  Flag line = false;
  Flag bars = true;
  Flag foot = false;
  Flag headed = false;
  Flag brief = false;
};

constexpr Whole LISTED = 5;
constexpr Whole BRIEF = 3;

auto page(const Sheet &sheet, const Frame &frame, const Text &text) -> String;

auto nested(const String &page, Float x, Float y, Whole deep) -> String;

auto deep(const Sheet &sheet, const Text &text = {}) -> Float;

auto wide(const Sheet &sheet, Flag bars, const Text &text = {}) -> Float;

auto tall(const Sheet &sheet, const Frame &frame, const Text &text) -> Float;

auto name(const Sheet &sheet, const Field &field, const Text &text) -> String;

auto unit(const Sheet &sheet, const Field &field, const Text &text) -> String;

auto word(const Sheet &sheet, const Field &field, Whole word, const Text &text)
  -> String;

}  // namespace PHOTO::SHEET
