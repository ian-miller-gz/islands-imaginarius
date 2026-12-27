// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.lit.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 20;

void turned() {
  LAYERS::settle();
  LAYERS::lined();
  LAYERS::naming();
  LAYERS::presses();
  LAYERS::opacity();
  LAYERS::blends();
  LAYERS::menus();
  LAYERS::locks();
  LAYERS::foot();
  LAYERS::HOLD::lay();
  LAYERS::dimmed();
  LAYERS::lined();
  LAYERS::rows();
  LAYERS::thumbs();
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = LAYERS::NAME, .stage = TURN, .rank = ::RANK, .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = LAYERS::PAGE,
      .layout = LAYERS::PAGE,
      .rank = FACE::PANEL,
      .under = LAYERS::thumbed,
      .panel = "layers.panel",
      .seat = DOCK::GET::seat}) &&
  DOCK::offer(
    DOCK::Panel{
      .name = LAYERS::PAGE,
      .page = LAYERS::PAGE,
      .title = "dock.layers",
      .group = DOCK::LAYERS,
      .key = "Layers"});

}  // namespace

auto PHOTO::VIEWS::LAYERS::shown() -> const PICTURE::Picture& {
  return SURFACE::GET::shown(DOCUMENTS::GET::front());
}

auto PHOTO::VIEWS::LAYERS::aimed(const PICTURE::Picture& picture) -> Whole {
  const PICTURE::Picture& own = DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
  const Flag made = PICTURE::STACK::row(own, picture.aimed) == NONE;
  const Flag gone = PICTURE::STACK::row(picture, own.aimed) == NONE;
  return made || gone ? picture.aimed : own.aimed;
}

auto PHOTO::VIEWS::LAYERS::GET::page() -> GUI::Handle {
  return FACE::GET::page(PAGE);
}
