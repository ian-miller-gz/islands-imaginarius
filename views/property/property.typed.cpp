// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "property.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PROPERTY::hand;

auto typed(GUI::Handle page, const SHEET::Sheet &sheet) -> VALUES::Told {
  if (VALUES::peek(PROPERTY::NAME, sheet, PROPERTY::standing()))
    return VALUES::PULLED;
  if (!hand().typed || GUI::GET::seated(page)) return VALUES::STILL;
  if (VALUES::GET::escaped(PROPERTY::NAME))
    return PROPERTY::drop(), VALUES::STILL;
  hand().typed = false;
  return VALUES::SET;
}

}  // namespace

void PHOTO::VIEWS::PROPERTY::heard(VALUES::Told told, const Pull &now) {
  Pull &pull = hand();
  if (told == VALUES::SET && pull.deaf) return void(pull = {});
  if (told == VALUES::STILL || pull.deaf) return;
  if (!pull.stands) pull = now;
  if (locked(SESSION::DOCUMENTS::GET::picture(pull.document)))
    return void(pull = {.deaf = told == VALUES::PULLED});
  pull.stands = pull.fresh = true;
  pull.landing = told == VALUES::SET;
}

void PHOTO::VIEWS::PROPERTY::hear(
  GUI::Handle page, const SHEET::Sheet &sheet, const Pull &now) {
  const VALUES::Told turned = VALUES::turn(NAME, sheet, standing());
  const VALUES::Told told = std::max(turned, seeded(page, standing()));
  const VALUES::Told typed = ::typed(page, sheet);
  heard(std::max(told, typed), now);
  if (typed == VALUES::PULLED) hand().typed = true;
}
