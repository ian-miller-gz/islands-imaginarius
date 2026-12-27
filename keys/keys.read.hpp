// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "keys.hpp"

namespace PHOTO::KEYS {

struct Heard {
  INPUT::KEYS::Event event;
  Whole down = 0;
  Flag free = true;
  INPUT::Chord now;
};

auto read(const Heard &heard) -> std::optional<Chord>;

auto stated(const INPUT::KEYS::Event &event) -> Flag;

auto alted(INPUT::KEYS::Action action) -> Flag;

auto summons(const Chord &chord) -> Flag;

struct Lone {
  Whole code = 0;
  INPUT::Chord now;
  Float next = 0.0f;
  Flag told = false;
};

struct Beat {
  Float now = 0.0f;
  Flag held = false;
};

struct Due {
  std::optional<Chord> chord;
  Flag repeated = false;
};

auto due(Lone &lone, const Heard &heard, const Beat &beat) -> Due;

}  // namespace PHOTO::KEYS
