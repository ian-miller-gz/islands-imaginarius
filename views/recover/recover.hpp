// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::RECOVER {

constexpr STRING::Hot NAME = "recover", ROWS = "recover.rows";
constexpr STRING::Hot TAKE = "recover.take", DROP = "recover.drop";
constexpr STRING::Hot OPEN = "recover.open";
constexpr RAISED::Control DOOR = BAR::at("file");
constexpr Whole MOST = 5;
constexpr Float PITCH = 48.0f;

struct Standing {
  Mode mode = OFFER;
  String path;
  String marked;
};
auto standing() -> Standing &;

void raise(const Standing &wanted, const RAISED::Control &at);

void offer();

void answered(GUI::Handle page);
void chosen(GUI::Handle page);

void size(GUI::Handle page);

void rows(GUI::Handle page);

void draw(GUI::Handle page);

void lay(GFX::Pass &pass, const GFX::Viewport &inside);

}  // namespace PHOTO::VIEWS::RECOVER
