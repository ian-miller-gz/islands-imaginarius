// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.leaving.hpp"

#include <algorithm>
#include <island/graphics/windows.hpp>

#include "../session.hpp"
#include "../text.hpp"
#include "views.bar.hpp"
#include "raised/raised.question.hpp"
#include "split/split.cross.hpp"
#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.leaving.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LEAVING::standing;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "leaving";
constexpr RAISED::Control DOOR = BAR::at("file");
constexpr Whole LATE = 200;
enum Answer { SAVE, DROP, STAY };

void (*saved)(Whole document) = nullptr;

void asked(const String &name, const RAISED::Control &at) {
  QUESTION::raise(
    ::NAME,
    {.text = PHOTO::TEXT::fill("leaving.save", {name}),
     .answers =
       {PHOTO::TEXT::get("leaving.first"), PHOTO::TEXT::get("leaving.second"),
        PHOTO::TEXT::get("question.cancel")}},
    at);
}

void answered(Whole answer) {
  auto &[document, work, quitting, saving, ending, rest, dropped, passed,
         due] =
    standing();
  if (answer == ::STAY) return LEAVING::stay();
  if (answer == ::SAVE) {
    saving = true;
    return work != nullptr ? work->save() : ::saved(document);
  }
  if (!quitting) {
    LEAVING::shut(document, JOURNAL::CLOSED);
    return LEAVING::next();
  }
  if (work != nullptr) passed.push_back(work);
  if (work == nullptr) dropped.push_back(document);
  LEAVING::onward();
}

void turned() {
  GFX::WINDOWS::MAIN::hold(true);
  if (GFX::WINDOWS::MAIN::closing()) LEAVING::quit();
  if (const Whole answer = QUESTION::taken(::NAME);
      answer != NONE && LEAVING::stands())
    ::answered(answer);
  LEAVING::follow();
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::LATE, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::LEAVING::hold(void (*save)(Whole document)) {
  ::saved = save;
}

void PHOTO::VIEWS::LEAVING::ask(const Work &work) {
  ::asked(PHOTO::TEXT::get(work.name), ::DOOR);
}

void PHOTO::VIEWS::LEAVING::ask(Whole document, Flag quitting) {
  DOCUMENTS::front(document);
  const SPLIT::Cross cross = SPLIT::GET::cross(SPLIT::GET::focus(), document);
  const Flag door = quitting || cross.id.empty();
  ::asked(
    SESSION::FILE::GET::name(document),
    door ? ::DOOR : RAISED::Control{cross.page, cross.id.c_str()});
}
