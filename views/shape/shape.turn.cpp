// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHAPE::Act;
using SHAPE::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "shape.pull";
constexpr Whole DRAWN = 105;

auto placed(const Act &now, const TOOLS::FIGURE::Box &box) -> PICTURE::Rule {
  PICTURE::Rule rule = now.rule;
  const std::pair<STRING::Hot, double> numbers[] = {
    {"x", box.x}, {"y", box.y}, {"w", box.w}, {"h", box.h}};
  for (const auto &[id, value] : numbers)
    rule = RECIPE::VECTOR::with(rule, id, {Float(value)});
  return rule;
}

auto named(const Act &now) -> String {
  Vector<String> names;
  for (const PICTURE::Layer &layer :
       DOCUMENTS::GET::picture(now.document).layers)
    names.push_back(layer.facts.name);
  return PHOTO::PALETTE::NAMES::next(
    names, PHOTO::TEXT::get(String("tool.") + now.tool));
}

auto drawn(Act &now) -> VECTOR::Answer {
  const TOOLS::FIGURE::Box box = SHAPE::box(now);
  if (now.shown && now.box == box) return VECTOR::OPEN;
  const PICTURE::Rule rule = ::placed(now, box);
  const VECTOR::Answer answer =
    now.pixels ? VECTOR::paint(now.document, rule)
               : VECTOR::add(now.document, PICTURE::SHAPE, ::named(now), rule);
  if (answer != VECTOR::OPEN) return answer;
  SHAPE::guide(now, rule);
  now.box = box;
  now.shown = true;
  return answer;
}

void ended() {
  const Flag held = !act().released;
  static_cast<void>(SHAPE::drop());
  if (held) PRESS::drop();
}

void turned() {
  Act &now = act();
  if (now.document == 0) return;
  if (now.shown && !VECTOR::GET::standing(now.document)) return ::ended();
  if (!SHAPE::pulled(now)) {
    if (now.released) return static_cast<void>(SHAPE::drop());
    if (std::exchange(now.shown, false)) VECTOR::drop();
    return;
  }
  const VECTOR::Answer answer = ::drawn(now);
  if (answer == VECTOR::REFUSED) return ::ended();
  if (answer == VECTOR::WAIT || !now.released) return;
  VECTOR::land(String("tool.") + now.tool);
  now.shown = false;
  static_cast<void>(SHAPE::drop());
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind != PICTURE::FRAMED || told.document != act().document)
    return;
  const double sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  for (PATH::Point *end : {&act().from, &act().to}) {
    end->x += sign * double(told.edit.corner.x);
    end->y += sign * double(told.edit.corner.y);
  }
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(SHAPE::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::DRAWN, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = ::NAME, .told = ::told, .closed = ::closed});

}  // namespace
