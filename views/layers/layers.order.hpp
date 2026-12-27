// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PHOTO::VIEWS::LAYERS {

constexpr STRING::Hot RISE = "Bring forward", SINK = "Send backward";
constexpr STRING::Hot TOP = "Bring to front", BOTTOM = "Send to back";

auto moves(Whole document, PICTURE::STACK::Way way) -> Flag;

void move(Whole document, PICTURE::STACK::Way way);

struct Carried {
  Whole layer = 0;
  Flag copy = false;
};
auto carried() -> Carried;

auto lifted(Whole layer) -> Flag;

struct Aim {
  STRING::Hot door = "";
  TOOLS::CARRY::Landing landing;
  Flag lands = false;
};

void pointed(GUI::Handle page, const Aim &aim);

void cleared(GUI::Handle page);

auto doored(GUI::Handle page) -> STRING::Hot;

auto door() -> String;

void given(STRING::Hot door, Whole document, const Vector<Whole> &layers);

}  // namespace PHOTO::VIEWS::LAYERS
