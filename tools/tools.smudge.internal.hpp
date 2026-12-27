// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../recipe.hpp"
#include "tools.smudge.hpp"
#include "tools.stroke.form.hpp"

namespace PHOTO::TOOLS::SMUDGE {

using RECIPE::Lane;

struct Wet {
  RECIPE::Lanes lanes;
  std::array<Float, PICTURE::SIDE * PICTURE::SIDE> moved{};
  PICTURE::Cells weight{};
  Flag stale = false;
};

struct Smudge {
  PICTURE::Picture before, drawn;
  PICTURE::SEARCH::Reader reader;
  Flag all = false;
  STROKE::Form form;
  Float step = 1, kept = 0;
  Vector<STROKE::Place> last;
  Float gone = 0;
  Vector<STROKE::Place> dabs;
  Map<Whole, std::unique_ptr<Wet>> wets;
  Whole side = 0;
  Vector<Lane> carried;
  Flag begun = false;
};

auto box(const Smudge &smudge, const STROKE::Place &at) -> PICTURE::Window;

void dab(Smudge &smudge, const STROKE::Place &at, const WORK::Share &share);

void wet(const Smudge &smudge, Wet &wet, Whole tile);

void rub(Smudge &smudge, Wet &wet, const STROKE::Place &at, Whole tile);

auto dried(const Smudge &smudge, Whole tile) -> PICTURE::Tile;

}  // namespace PHOTO::TOOLS::SMUDGE
