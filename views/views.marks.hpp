// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include <common.hpp>

#include "../palette.hpp"

namespace PHOTO::VIEWS::MARKS {

struct Mark {
  STRING::Hot name = "";
  STRING::Hot art = "";
};

auto offer(const Mark &mark) -> Flag;

struct Drawing {
  STRING::Hot name = "";
  STRING::Hot paths = "";
};

auto offer(const Drawing &drawing) -> Flag;
auto offer(std::span<const Drawing> drawings) -> Flag;

void draft();

auto scaled() -> Flag;

struct Picture {
  STRING::Hot name = "";
  Whole w = 0, h = 0;
  auto (*texel)(Whole x, Whole y) -> PHOTO::PALETTE::Colour = nullptr;
};

auto offer(const Picture &picture) -> Flag;

void draw();

void bind();

namespace GET {

auto drawings() -> const Vector<Drawing> &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::MARKS
