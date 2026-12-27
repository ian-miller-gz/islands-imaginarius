// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../views.snap.hpp"
#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MARQUEE::SELECT::held;

auto kept(Integer from, Integer to, Float way) -> Integer {
  return way * Float(to - from) < 0.0f ? from : to;
}

}  // namespace

auto PHOTO::VIEWS::MARQUEE::size() -> PICTURE::Size {
  return SESSION::DOCUMENTS::GET::picture(act().document).size;
}

void PHOTO::VIEWS::MARQUEE::chorded(Act &now, const INPUT::Chord &held) {
  SELECT::Rule &rule = now.choice.rule;
  now.spent.shift = now.spent.shift && held.shift;
  now.spent.alt = now.spent.alt && held.alt;
  const Flag square = held.shift && !now.spent.shift;
  const Flag centred = held.alt && !now.spent.alt;
  now.stale = now.stale || square != rule.square || centred != rule.centred;
  rule.square = square;
  rule.centred = centred;
}

void PHOTO::VIEWS::MARQUEE::carried(Act &now, PICTURE::Cell last) {
  const PICTURE::Cell by{now.to.x - last.x, now.to.y - last.y};
  now.from = held({now.from.x + by.x, now.from.y + by.y}, size());
  now.by = {now.by.x + by.x, now.by.y + by.y};
  SELECT::carry(now.path, by);
}

void PHOTO::VIEWS::MARQUEE::lined(Act &now, const PRESS::Pull &pull) {
  const PICTURE::Cell last = now.from;
  auto [x, y] = SNAP::cell(pull.region, pull.from, pull.to);
  const VIEWPORT::Point from{
    pull.from.x + Float(now.by.x), pull.from.y + Float(now.by.y)};
  now.from = held({x + now.by.x, y + now.by.y}, size());
  const PICTURE::Cell to =
    held(SNAP::cell(pull.region, pull.to, from), size());
  now.to = {
    ::kept(now.from.x, to.x, pull.to.x - from.x),
    ::kept(now.from.y, to.y, pull.to.y - from.y)};
  now.stale = now.stale || last != now.from;
}
