// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::TRANSFORM {

using TOOLS::HANDLES::Box;

constexpr STRING::Hot NAME = "transform", ACT = "act.transform";
constexpr STRING::Hot OUTLINED = "act.outline";

struct Once {
  PICTURE::Matrix about;
  String act;
};

struct Act {
  Whole document = 0;
  TOOLS::HANDLES::Mode mode = TOOLS::HANDLES::FREE;
  Box start, box;
  PICTURE::Corners shown;
  PICTURE::Reading read = PICTURE::BICUBIC;
  Flag outline = false;
  Flag even = false;
  Flag opened = false;
  Flag ready = false;
  Flag pulled = false;
  Flag numbered = false;
  std::optional<Once> once;
  Vector<Box> past, future;
};

auto act() -> Act &;

struct Choice {
  Flag linked = true;
  Whole reading = 0;
};

auto choice() -> Choice &;

auto ready() -> Flag;

void turn();

void laid();

void begin(const Act &wanted);

void outline(Whole document);

void change(const Box &box);

auto back() -> Flag;
auto forth() -> Flag;

void clear();

auto taken() -> PICTURE::Size;

auto numbers() -> std::optional<TOOLS::HANDLES::Numbers>;

auto options() -> const ROSTER::Tool &;

void show();

namespace GET {

auto again() -> Flag;

}  // namespace GET

void again(Whole document);

}  // namespace PHOTO::VIEWS::TRANSFORM
