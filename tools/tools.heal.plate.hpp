// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <limits>

#include "../work.hpp"
#include "tools.heal.grid.hpp"

namespace PHOTO::TOOLS::HEAL {

constexpr Integer REACH = 3;
constexpr Float NEVER = std::numeric_limits<Float>::max();

struct Plate {
  Grid grid;
  Vector<Float> colours;
  Vector<Float> trusts;
  Vector<Whole> aims;
  Vector<PICTURE::Channel> sources;
};

struct Match {
  Vector<Whole> from;
  Vector<Float> costs;
};

void trusted(Plate &plate);

auto listed(Plate &plate) -> Flag;

auto halved(const Plate &plate) -> Plate;

auto levels(const Plate &plate) -> Whole;

void smoothed(Plate &plate);

auto matched(const Plate &plate, const Plate *coarse, const Match *match)
  -> Match;

auto sought(
  const Plate &plate, Match &match, Whole round, const WORK::Share &share)
  -> Flag;

auto voted(Plate &plate, const Match &match, const WORK::Share &share) -> Flag;

void grained(Plate &plate, const Match &match);

auto mended(Plate &plate, const WORK::Share &share) -> Flag;

auto apart(const Plate &plate, Whole one, Whole other, Float most) -> Float;

auto chance(Whole one, Whole other) -> Whole;

}  // namespace PHOTO::TOOLS::HEAL
