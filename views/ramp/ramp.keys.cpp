// SPDX-License-Identifier: AGPL-3.0-or-later
#include "ramp.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Answer;
namespace NATIVE = INPUT::KEYS;

auto opened() -> Flag { return GUI::GET::seated(FACE::GET::page(RAMP::NAME)); }

auto deleted() -> Answer {
  if (::opened()) return HEARING::PASSED;
  RAMP::remove();
  return HEARING::TAKEN;
}

auto undone() -> Answer {
  if (::opened()) return HEARING::PASSED;
  static_cast<void>(RAMP::undo());
  return HEARING::TAKEN;
}

auto entered() -> Answer {
  if (::opened()) return HEARING::PASSED;
  RAISED::lower();
  return HEARING::TAKEN;
}

struct Key {
  KEYS::Row row;
  auto (*hear)() -> Answer = nullptr;
  Flag again = false;
};
const Key KEYED[] = {
  {{.chord = {.action = NATIVE::DELETE}}, ::deleted},
  {{.chord = {.action = NATIVE::ERASE}}, ::deleted},
  {{.chord = {.code = 'Z', .control = true}}, ::undone, true},
  {{.chord = {.code = 'Z', .control = true, .alt = true}}, ::undone, true},
  {{.chord = {.action = NATIVE::ENTER}}, ::entered}};

}  // namespace

auto PHOTO::VIEWS::RAMP::heard(const KEYS::Chord &struck, Flag repeated)
  -> HEARING::Answer {
  for (const Key &key : ::KEYED)
    if (KEYS::met(key.row, struck))
      return repeated && !key.again ? HEARING::TAKEN : key.hear();
  return HEARING::PASSED;
}
