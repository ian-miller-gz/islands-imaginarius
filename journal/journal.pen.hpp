// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <deque>
#include <functional>
#include <memory>
#include <variant>

#include "../history.hpp"
#include "journal.track.hpp"

namespace PHOTO::JOURNAL {

constexpr Whole SLICE = 64;
constexpr Whole SHARED = 512;

using Part = std::function<Flag(Whole part)>;
using Share = std::function<Flag(Whole parts, const Part &part)>;

struct Step {
  Integer time = 0;
  Whole base = 0;
  HISTORY::Entry entry;
};

struct Walk {
  Integer time = 0;
  Whole standing = 0;
  PICTURE::Picture picture;
};

struct Known {
  std::weak_ptr<const void> tile;
  Whole number = 0;
};

struct Owed {
  Whole number = 0;
  PICTURE::Tile tile;
  PICTURE::Shade shade;
};

struct Pen {
  std::deque<std::variant<Step, Walk>> acts;
  Map<const void *, Known> known;
  Whole count = 0;
  Track track;
  Bytes record;
  Vector<Owed> owed;
  Whole next = 0;
};

auto begin(const Head &head, const PICTURE::Picture &picture, Whole standing)
  -> Pen;

auto whole(const PICTURE::Picture &picture, const Head &head, Whole standing)
  -> Pen;

void add(Pen &pen, Step step);
void add(Pen &pen, Walk walk);

auto turn(
  Pen &pen, Bytes &out, Whole tiles = SLICE, const Share *share = nullptr)
  -> Flag;

}  // namespace PHOTO::JOURNAL
