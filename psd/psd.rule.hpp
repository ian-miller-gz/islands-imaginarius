// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../recipe.hpp"
#include "psd.bytes.hpp"

namespace PHOTO::PSD {

struct Block {
  String key;
  Bytes body;
};

struct Taken {
  PICTURE::Rule rule;
  Flag near = false;
};

struct Numbers {
  const RECIPE::Row *row = nullptr;
  SHEET::Values values;
};

struct Trade {
  STRING::Hot recipe = "";
  STRING::Hot key = "";
  auto (*told)(const PICTURE::Recipe &recipe) -> Vector<Block> = nullptr;
  auto (*made)(Body body) -> Taken = nullptr;
  void (*greyed)(Numbers &numbers) = nullptr;
};

auto offer(const Trade &trade) -> Flag;

auto trade(const PICTURE::Rule &rule) -> const Trade *;
auto trade(const String &key) -> const Trade *;

auto numbers(STRING::Hot recipe) -> Numbers;
void set(Numbers &numbers, STRING::Hot field, Float value, Whole page = 0);
auto made(Numbers numbers) -> PICTURE::Rule;

auto greyed(const PICTURE::Rule &rule) -> PICTURE::Rule;

auto told(
  const PICTURE::Recipe &recipe, STRING::Hot field, Whole page = 0,
  Float by = 1) -> std::int64_t;

}  // namespace PHOTO::PSD
