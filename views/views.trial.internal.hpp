// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <memory>
#include <optional>

#include "split/split.hpp"
#include "views.surface.sight.hpp"
#include "views.trial.hpp"

namespace PHOTO::VIEWS::TRIAL {

constexpr STRING::Hot NAME = "trial";

struct View {
  Whole asked = 0;
  SURFACE::Sight covered;
  PICTURE::Picture picture;
};

struct Standing {
  Whole document = 0;
  STRING::Hot whose = "";
  PICTURE::Picture before, shown;
  std::optional<BAKE::Want> want;
  Whole asked = 0;
  std::array<View, SPLIT::REGIONS> views;
  std::shared_ptr<BAKE::Work> work;
  Flag landing = false;
  Flag landed = false;
};

auto state() -> Standing &;

struct Bake {
  Whole region = 0, asked = 0;
  SURFACE::Sight part;
  SURFACE::Sight view;
  Flag joined = false;
  std::shared_ptr<BAKE::Work> work;
};

auto wanted(Whole region) -> std::optional<Bake>;

void begin(Bake bake);

auto rate() -> Float;

void learn(Float seconds);

auto busy() -> Flag;

void halt();

void laid(const Bake &bake);

}  // namespace PHOTO::VIEWS::TRIAL
