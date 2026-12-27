// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"
#include "form.last.hpp"
#include "form.seeded.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::Standing;
using FORM::state;

auto ours() -> Flag {
  return std::string_view(TRIAL::GET::whose()) == FORM::NAME;
}

auto apart(const Standing &now) -> Flag { return now.form.rest != nullptr; }

auto ruled(const Standing &now) -> PICTURE::Rule {
  return RECIPE::made(
    now.form.sheet.name,
    FORM::filled(now.form.sheet, now.values.values, now.given));
}

void tried(Standing &now) {
  now.owed = false;
  if (now.form.use == FORM::EDIT) return now.form.tried(now.values.values);
  TRIAL::show(BAKE::Want{.rule = ::ruled(now)});
}

auto opened(Standing &now) -> Flag {
  if (!now.tries) return true;
  if (::apart(now)) return now.opened = true;
  if (now.opened) return ::ours();
  const TRIAL::Answer answer = TRIAL::open(
    now.document, FORM::NAME, now.form.use != FORM::EDIT);
  now.opened = answer == TRIAL::OPEN;
  return answer != TRIAL::REFUSED;
}

void landed(Standing &now) {
  if (now.tries && !::apart(now) && (now.owed || !FORM::previewed()))
    ::tried(now);
  FORM::kept().insert_or_assign(now.form.sheet.name, now.values.values);
  if (now.form.use == FORM::EDIT) {
    now.form.land(now.values.values);
  } else {
    FORM::keep(*::ruled(now));
    TRIAL::land(PICTURE::LAID, now.form.sheet.title);
  }
  now.landed = true;
  if (::ours() && !TRIAL::GET::landing()) static_cast<void>(TRIAL::drop());
  RAISED::lower(FORM::NAME);
}

}  // namespace

void PHOTO::VIEWS::FORM::turn() {
  Standing &now = state();
  if (SESSION::DOCUMENTS::GET::front() != now.document || !::opened(now))
    return RAISED::lower(NAME);
  if (seeds(FACE::GET::page(NAME))) now.owed = true;
  if (now.tries && !now.opened) return;
  if (now.called) return ::landed(now);
  if (!now.tries || !now.owed) return;
  if (previewed()) return ::tried(now);
  now.owed = false;
  ::apart(now) ? now.form.rest() : TRIAL::rest();
}

void PHOTO::VIEWS::FORM::withdraw() {
  const Standing &now = state();
  if (now.landed) return;
  if (now.form.drop != nullptr) now.form.drop();
  if (now.opened && ::ours()) static_cast<void>(TRIAL::drop());
}
