// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/graphics/windows.hpp>
#include <metrics.hpp>

#include "views.ants.hpp"
#include "views.counted.hpp"
#include "views.dress.hpp"
#include "views.face.sheets.hpp"
#include "views.files.hpp"
#include "views.frame.hpp"
#include "views.hearing.hpp"
#include "views.marks.hpp"
#include "views.plate.hpp"
#include "views.posed.hpp"
#include "views.stages.hpp"
#include "views.texture.hpp"
#include "views.trial.hpp"
#include "views.typing.hpp"
#include "views.wire.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot BASE = "photo", GROUND = "sheet";
constexpr Float MOST = 0.1f;

void drawn() {
  const METRICS::Scope span("photo.draw");
  GFX::Pass pass = {
    .clear = GUI::GET::style(FACE::GET::page(::BASE), ::GROUND).color,
    .viewport = GFX::WINDOWS::MAIN::viewport()};
  STAGES::lay(pass);
  FACE::draw(pass);
  GFX::PASSES::submit(std::move(pass));
}

}  // namespace

auto PHOTO::VIEWS::open(STRING::Hot assets) -> Status {
  GUI::wary(true);
  GUI::level(true);
  MARKS::bind();
  DRESS::open();
  FILES::called();
  return FACE::open(assets);
}

void PHOTO::VIEWS::frame() {
  if (MARKS::scaled()) FACE::again();
  FACE::turn();
  STAGES::run(HEAD);
  FACE::place();
  HEARING::hear();
  STAGES::run(TURN);
  FACE::place();
  ::drawn();
  STAGES::run(AFTER);
  FACE::leave();
}

void PHOTO::VIEWS::close() {
  HEARING::take();
  ANTS::close();
  TYPING::close();
  TRIAL::close();
  COUNTED::close();
  POSED::close();
  WIRE::close();
  SURFACE::close();
  PLATE::close();
  TEXTURE::close();
  FACE::close();
}

auto PHOTO::VIEWS::GET::seconds() -> Float {
  return std::min(CLOCK::GET::delta(), ::MOST);
}
