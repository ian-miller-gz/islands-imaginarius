// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../tools.hpp"

namespace PHOTO::VIEWS::STROKE {

struct Press {
  Whole document = 0;
  const PICTURE::Picture &picture;
  VIEWPORT::Point at;
  Flag shift = false, alt = false;
};

struct Engine {
  std::function<void(const TOOLS::STROKE::Place &place)> reach;
  std::function<const PICTURE::Picture &(const WORK::Share &share)> turn;
  std::function<const PICTURE::Picture &(Float seconds)> timed;
  std::function<Whole()> owed;
  std::function<void(const PICTURE::Window &seen)> look;
  STRING::Hot act = "";
};

struct Way {
  STRING::Hot tool = "", act = "";
  auto (*begin)(const Press &press) -> Engine = nullptr;
  void (*made)(Whole document) = nullptr;
  Flag alt = false;
  auto (*tip)() -> TOOLS::STROKE::Tip = nullptr;
};

auto offer(const Way &way) -> Flag;

auto engine(const Press &press, const TOOLS::Paint &paint, Float flow = 100)
  -> Engine;

auto engine(std::shared_ptr<TOOLS::STROKE::Stroke> stroke) -> Engine;

auto tip(STRING::Hot tool, Flag hard = false) -> TOOLS::STROKE::Tip;

auto part(Float cent) -> PICTURE::Channel;

auto drop() -> Flag;

struct Along {
  PICTURE::Picture from;
  Whole back = 0;
  Vector<Vector<TOOLS::STROKE::Place>> lines;
  String act;
};

auto along(Whole document, STRING::Hot tool, Along wanted) -> Flag;

struct Told {
  Whole laid = 0;
  Whole frames = 0;
  Whole owed = 0;
  Float most = 0, sum = 0;
};

namespace GET {

auto standing() -> Flag;

auto tip() -> TOOLS::STROKE::Tip;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::STROKE
