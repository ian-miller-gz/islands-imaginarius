// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <functional>

#include "../picture.hpp"
#include "../sheet.hpp"

namespace PHOTO::RECIPE {

enum Use {
  ADJUST,
  SPREAD,
  MAKE,
  EFFECT
};

struct Field {
  PICTURE::Window window;
  Whole level = 0;
  Vector<Float> red, green, blue, alpha;
};

struct Place {
  PICTURE::Size size;
  PICTURE::Window bounds;
  Whole level = 0;
};

struct Reader;

using Kernel = std::function<void(const Field &from, Field &to)>;
using Gather = std::function<void(Reader &from, Field &to)>;

struct Count {
  std::array<std::array<Whole, 256>, 4> channels{};
};

struct Row {
  SHEET::Sheet sheet = {};
  Use use = ADJUST;
  Flag layered = false;
  Flag beneath = false;
  STRING::Hot menu = "";
  Whole rank = 0;
  auto (*point)(const PICTURE::Recipe &recipe) -> PICTURE::Point = nullptr;
  auto (*kernel)(const PICTURE::Recipe &recipe, const Place &place)
    -> Kernel = nullptr;
  auto (*gather)(const PICTURE::Recipe &recipe, const Place &place)
    -> Gather = nullptr;
  auto (*need)(
    const PICTURE::Recipe &recipe, const PICTURE::Window &to,
    const Place &place) -> PICTURE::Window = nullptr;
  auto (*seed)(const Count &count) -> SHEET::Values = nullptr;
};

auto offer(const Row &row) -> Flag;

auto rows() -> const Vector<Row> &;

auto row(const String &name) -> const Row *;

auto made(const String &name, SHEET::Values values, Vector<String> words = {})
  -> PICTURE::Rule;

auto told(const PICTURE::Recipe &recipe, STRING::Hot field, Whole page = 0)
  -> Float;

auto counted(const PICTURE::Picture &picture) -> Count;

}  // namespace PHOTO::RECIPE
