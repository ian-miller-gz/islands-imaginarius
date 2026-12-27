// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../../views.hpp"

namespace PHOTO::VIEWS::VALUES {

struct Row {
  STRING::Hot page = "";
  GUI::Handle document = GUI::NONE;
  const SHEET::Sheet &sheet;
  Whole field = 0;
  STRING::Hot id = "";
  Standing &standing;
};

auto field(const Row &row) -> const SHEET::Field &;

auto resting(const Row &row) -> Float;

auto value(const Row &row) -> Float &;

auto pressed(const Row &row, const String &id) -> Flag;

auto idle(const Row &row) -> Flag;

void dimmed(const Row &row);

auto numbered(const Row &row) -> Told;
auto ticked(const Row &row) -> Told;
auto chosen(const Row &row) -> Told;
auto paged(const Row &row) -> Told;
auto coloured(const Row &row) -> Told;
auto ramped(const Row &row) -> Told;
auto boarded(const Row &row) -> Told;
auto acted(const Row &row) -> Told;

auto mixing(STRING::Hot page) -> Flag;

auto ramping(STRING::Hot page) -> Flag;

void strip(const Row &row, const GFX::Viewport &place, GFX::Pass &pass);

struct Pull {
  String page, id;
  Flag stands = false, pulled = false;
  Float from = 0.0f, value = 0.0f;
};
auto pull() -> Pull &;

auto pulled(const Row &row, Float now) -> std::optional<Float>;

struct Typing {
  String page, id;
  Integer turns = 0;
  String text;
};
auto typing() -> Typing &;

}  // namespace PHOTO::VIEWS::VALUES
