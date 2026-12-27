// SPDX-License-Identifier: AGPL-3.0-or-later
#include "ramp.hpp"
#include "ramp.seats.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

void laid(STRING::Hot id, const RAMP::Ramp &ramp, GFX::Pass &pass) {
  const GUI::Handle page = FACE::GET::page(RAMP::NAME);
  const auto [x, y] = GUI::GET::origin(page, id);
  const auto [w, h] = GUI::GET::measured(page, id);
  RAMP::lay(
    id, ramp, ROOM::placed({x + 1.0f, y + 1.0f, w - 2.0f, h - 2.0f}), pass);
}

}  // namespace

void PHOTO::VIEWS::RAMP::under(GFX::Pass &pass, const GFX::Viewport &) {
  for (const auto &[name, whose, own] : ready())
    ::laid(name, worn(whose, own), pass);
  ::laid(SEATS::STRIP, state().now.ramp, pass);
}
