// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../bake.hpp"
#include "views.values.hpp"

namespace PHOTO::VIEWS::PROPERTY {

constexpr STRING::Hot NAME = "properties";

struct Head {
  String title;
  String mark;
};

struct Case {
  STRING::Hot name = "";
  Whole rank = 0;
  auto (*suits)(const PICTURE::Picture &picture) -> Flag = nullptr;
  auto (*head)(const PICTURE::Picture &picture) -> Head = nullptr;
  auto (*said)(const PICTURE::Picture &picture) -> String = nullptr;
  auto (*sheet)(const PICTURE::Picture &picture)
    -> const SHEET::Sheet * = nullptr;
  auto (*got)(const PICTURE::Picture &picture) -> SHEET::Values = nullptr;
  auto (*made)(const PICTURE::Picture &picture, const SHEET::Values &values)
    -> PICTURE::Edit = nullptr;
  auto (*want)(const PICTURE::Picture &picture, const SHEET::Values &values)
    -> BAKE::Want = nullptr;
  STRING::Hot worked = "";
  void (*act)(Whole document, const String &field) = nullptr;
  Flag footed = false;
};

auto offer(const Case &one) -> Flag;

void seeds(
  auto (*asked)(
    GUI::Handle page, const RECIPE::Row &row, VALUES::Standing &standing)
    -> VALUES::Told);

void veil(Whole document, Whole layer);

auto put(const String &field, Float value, Whole page = 0) -> Flag;

namespace GET {

auto told() -> String;

}  // namespace GET

}  // namespace PHOTO::VIEWS::PROPERTY
