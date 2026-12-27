// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <memory>

#include "../../views.hpp"

namespace PHOTO::VIEWS::POSED {

namespace POSE = TOOLS::POSE;

constexpr STRING::Hot NAME = "posed";

struct View {
  Whole asked = 0;
  Whole level = 0;
  PICTURE::Window window;
};

struct Standing {
  Whole document = 0;
  STRING::Hot whose = "";
  POSE::Wish wish;
  POSE::Taking taking = POSE::LAYERS;
  PICTURE::Picture before;
  std::shared_ptr<POSE::Held> held;
  PICTURE::Cell by;
  Flag bent = false;
  POSE::Lie lie;
  Flag kept = false;
  Whole asked = 1;
  Float changed = 0.0f;
  std::array<View, SPLIT::REGIONS> views;
  Whole lined = 0;
  Flag landing = false, loose = false;
  String act;
  Flag landed = false;
  Whole late = 0;
  std::shared_ptr<int> work;
};

auto state() -> Standing &;

auto lying() -> POSE::Lie;

auto take() -> Flag;

auto tiled(const PICTURE::Window &window) -> PICTURE::Window;

auto holds(const PICTURE::Window &one, const PICTURE::Window &other) -> Flag;

auto seen(const SURFACE::Sight &sight, Whole level) -> PICTURE::Window;

auto tiles(const PICTURE::Window &window) -> Whole;

void lay();

void make(Whole region, const View &view);

auto busy() -> Flag;

void outline();

void lined();

void finish(Flag now);

void yield(Flag now);

}  // namespace PHOTO::VIEWS::POSED
