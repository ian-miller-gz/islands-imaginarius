// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "fill.stroke.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FILL::EDGE::Trial;
using FILL::EDGE::trial;
namespace EDGE = FILL::EDGE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "fill.stroke", TITLE = "edit.stroke";
constexpr Whole DRAWN = 125;

Whole numbers = 0;

auto ours() -> Flag {
  return std::string_view(TRIAL::GET::whose()) == ::NAME;
}

auto opened(Trial &now) -> Flag {
  if (now.stands && ::ours()) return true;
  if (now.stands) return EDGE::drop(), false;
  const TRIAL::Answer answer = TRIAL::open(now.document, ::NAME);
  if (answer == TRIAL::REFUSED) now = {};
  return now.stands = answer == TRIAL::OPEN;
}

void ended() {
  if (PICTURE::box(*trial().shape).to.x == 0)
    FOOT::note(FOOT::TOLD, "note.undrawn");
  trial() = {};
  TRIAL::land(PICTURE::LAID, ::TITLE);
}

void turned() {
  Trial &now = trial();
  if (now.document == 0 || !::opened(now)) return;
  if (!now.shows && !now.lands) {
    if (std::exchange(now.made, {})) TRIAL::rest();
    return;
  }
  if (now.works) return;
  if (now.made != now.asked) EDGE::begin();
  if (now.lands && now.made == now.asked) ::ended();
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::DRAWN, .turn = ::turned}) &&
  STEPS::offer(
    {.name = ::NAME,
     .rank = STEPS::PULL,
     .escape = [] { return trial().lands && EDGE::drop(); },
     .stands = [] { return trial().lands; },
     .ends = true});

}  // namespace

auto PHOTO::VIEWS::FILL::EDGE::trial() -> Trial & {
  static Trial one;
  return one;
}

auto PHOTO::VIEWS::FILL::EDGE::open() -> Flag {
  static_cast<void>(drop());
  const Whole front = DOCUMENTS::GET::front();
  if (!DOCUMENTS::free(front)) return false;
  trial() = {.document = front, .number = ++::numbers};
  return true;
}

void PHOTO::VIEWS::FILL::EDGE::show(const SHEET::Values &values) {
  trial().asked = look(values);
  trial().shows = true;
}

void PHOTO::VIEWS::FILL::EDGE::rest() { trial().shows = false; }

void PHOTO::VIEWS::FILL::EDGE::land(const SHEET::Values &values) {
  trial().asked = look(values);
  trial().lands = true;
}

auto PHOTO::VIEWS::FILL::EDGE::drop() -> Flag {
  const Trial last = std::exchange(trial(), {});
  if (last.document == 0) return false;
  if (last.works) static_cast<void>(MAKING::halt(last.document));
  if (last.stands && ::ours()) static_cast<void>(TRIAL::drop());
  return true;
}
