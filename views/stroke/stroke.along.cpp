// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "stroke.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TOOLS::STROKE::Place;
using PicturePart = std::shared_ptr<const PICTURE::Picture>;

constexpr STRING::Hot NAME = "stroke.along";
constexpr Whole LAID = 105;
constexpr Float BUDGET = 0.008f;

struct Run {
  Whole document = 0;
  STROKE::Way way;
  STROKE::Along wanted;
  Whole line = 0;
  Flag opened = false;
  PicturePart picture;
  STROKE::Engine engine;
};
Run run;

auto driven(const STROKE::Engine &engine) -> Flag {
  return engine.turn != nullptr || engine.timed != nullptr;
}

void begun() {
  const Vector<Place> &places = ::run.wanted.lines[::run.line];
  STROKE::act().way = ::run.way;
  ::run.engine = ::run.way.begin(
    {.document = ::run.document,
     .picture = *::run.picture,
     .at = {places.front().x, places.front().y}});
  if (!::driven(::run.engine)) return;
  for (const Place &place : places) ::run.engine.reach(place);
}

auto opened() -> Flag {
  if (::run.opened) return true;
  const TRIAL::Answer answer = TRIAL::open(::run.document, ::NAME, false);
  if (answer == TRIAL::REFUSED) ::run = {};
  if (answer != TRIAL::OPEN) return false;
  ::run.picture = std::make_shared<const PICTURE::Picture>(::run.wanted.from);
  return ::run.opened = true;
}

void laid() {
  const STROKE::Engine &engine = ::run.engine;
  const PICTURE::Picture &made = engine.timed
                                   ? engine.timed(::BUDGET)
                                   : engine.turn(WORK::CREW::share(::BUDGET));
  TRIAL::show(made);
  if (engine.owed() != 0) return;
  ::run.picture = std::make_shared<const PICTURE::Picture>(made);
  ::run.engine = {};
  if (++::run.line < ::run.wanted.lines.size()) return;
  const STROKE::Along last = std::exchange(::run, {}).wanted;
  PICTURE::Picture after = TRIAL::GET::shown(SPLIT::GET::focus());
  PICTURE::aim(after, last.back, {}, PICTURE::BODY);
  TRIAL::show(std::move(after));
  TRIAL::land(PICTURE::STACKED, last.act);
}

void turned() {
  if (::run.document == 0 || !::opened()) return;
  if (std::string_view(TRIAL::GET::whose()) != ::NAME) return void(::run = {});
  if (!::driven(::run.engine)) ::begun();
  if (::driven(::run.engine)) return ::laid();
  static_cast<void>(TRIAL::drop());
  ::run = {};
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::LAID, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::STROKE::along(Whole document, STRING::Hot tool, Along wanted)
  -> Flag {
  const Way *way = STROKE::way(tool);
  std::erase_if(wanted.lines, [](const auto &line) { return line.empty(); });
  const Flag idle = ::run.document == 0 && act().document == 0;
  if (way == nullptr || !idle || wanted.lines.empty()) return false;
  ::run = {.document = document, .way = *way, .wanted = std::move(wanted)};
  return true;
}
