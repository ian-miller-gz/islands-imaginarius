// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cctype>
#include <string_view>

#include "../../views.hpp"
#include "form.hpp"
#include "form.page.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Answer;
namespace NATIVE = INPUT::KEYS;

constexpr KEYS::Row PREVIEW = {.chord = {.code = Whole('P')}};
constexpr KEYS::Row OWN[] = {
  {.chord = {.code = NATIVE::TAB}},
  {.chord = {.action = NATIVE::ENTER}},
  {.chord = {.code = 'Z', .control = true}},
  {.chord = {.code = 'Z', .control = true, .alt = true}}};
constexpr std::string_view VIEW = "View", SIGNS = "-.,";

auto number(const KEYS::Chord &struck) -> Flag {
  if (struck.action != NATIVE::TEXT || struck.control || struck.alt)
    return false;
  if (struck.code >= 128) return false;
  return std::isdigit(int(struck.code)) != 0 ||
         ::SIGNS.contains(Char(struck.code));
}

void typed(const KEYS::Chord &struck) {
  if (FORM::first(FORM::state().sheet).empty()) return;
  const GUI::Handle page = FACE::GET::page(FORM::NAME);
  FORM::type(page);
  GUI::key(page, {.action = NATIVE::TEXT, .codepoint = struck.code});
}

auto passed(const KEYS::Chord &struck) -> Flag {
  for (const KEYS::Row &row : ::OWN)
    if (KEYS::met(row, struck)) return true;
  return HEARING::GET::act(struck).row.area == ::VIEW;
}

}  // namespace

auto PHOTO::VIEWS::FORM::hear(const KEYS::Chord &struck, Flag repeated)
  -> Answer {
  const Flag types = GUI::GET::seated(FACE::GET::page(NAME));
  if (struck.code == NATIVE::ESCAPE)
    return RAISED::lower(NAME), HEARING::TAKEN;
  if (types && KEYS::plain(struck)) return HEARING::TAKEN;
  if (::passed(struck)) return HEARING::PASSED;
  if (types) return HEARING::TAKEN;
  if (KEYS::met(::PREVIEW, struck) && !repeated) {
    previewed() = !previewed();
    state().owed = true;
  } else if (::number(struck)) {
    ::typed(struck);
  }
  return HEARING::TAKEN;
}
