// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "property.hpp"

namespace PHOTO::VIEWS::PROPERTY {

struct Pull {
  Whole document = 0, layer = 0;
  PICTURE::Face face = PICTURE::BODY;
  const Case *held = nullptr;
  Flag stands = false, deaf = false;
  Flag fresh = false;
  Flag landing = false;
  Flag typed = false;
  Flag trying = false;
};
auto hand() -> Pull &;

auto standing() -> VALUES::Standing &;

void seat();

auto ours() -> Flag;

void heard(VALUES::Told told, const Pull &now);

void hear(GUI::Handle page, const SHEET::Sheet &sheet, const Pull &now);

void step();

}  // namespace PHOTO::VIEWS::PROPERTY
