// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.stroke.trail.hpp"

namespace PHOTO::TOOLS::STROKE {

struct Form {
  Float radius = 0;
  Float rim = 0;
  Float cosine = 1, sine = 0;
  Float flat = 1;
  Float share = 1;
  Flag hard = false;
};

struct Pace {
  Float step = 0;
  Float flow = 0;
  Flag swept = false;
};

auto held(const Tip &tip) -> Tip;

auto form(const Tip &tip) -> Form;

auto pace(const Trail &trail) -> Pace;

auto fine(const Tip &tip) -> Flag;

auto length(const Place &way) -> Float;

auto sum(const Place &one, const Place &other, Float times) -> Place;

auto bent(const Place &before, const Place &from, const Place &to)
  -> Vector<Place>;

void hand(Trail &trail, const Leg &leg);

auto apart(const Leg &leg, Float x, Float y) -> Float;

auto core(const Form &form) -> Float;

void dot(Plane &plane, const Tip &tip, const Leg &leg, PICTURE::Cell corner);

struct Line {
  alignas(32) Float u[PICTURE::SIDE], w[PICTURE::SIDE], part[PICTURE::SIDE];
};

void weigh(Line &line, const Form &form);

void blend(Depth *depths, const Float *parts, const Leg &leg);

void press(
  Plane &plane, const Form &form, const Leg &leg, PICTURE::Cell corner);

}  // namespace PHOTO::TOOLS::STROKE
