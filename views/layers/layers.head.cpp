// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot ABLE = "paper", IDLE = "paper.idle";
constexpr Float SIZE = 14.0f, AROUND = 28.0f;

void faded(GUI::Handle page, const String &id, Flag idle) {
  const String bar = id + ".bar";
  CELLS::dim(page, id.c_str(), idle);
  GUI::set(page, bar.c_str(), GUI::Style{idle ? "slider.idle" : "slider"});
  if (idle) GUI::set(page, bar.c_str(), GUI::Value{0.0f});
}

void blended(GUI::Handle page, const String &name, Flag idle) {
  const String id = LAYERS::BLEND, value = id + ".value", more = id + ".more";
  const STRING::Hot style = idle ? ::IDLE : ::ABLE;
  const Float room = GUI::GET::measured(page, LAYERS::BLEND).w - ::AROUND;
  GUI::set(page, LAYERS::BLEND, GUI::Style{style});
  for (const String &part : {value, more})
    GUI::set(page, part.c_str(), GUI::GET::style(page, style).edge);
  GUI::set(page, value.c_str(), GUI::Text{ROOM::cut(name, ::SIZE, room)});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::head(
  GUI::Handle page, Whole document, const PICTURE::Picture &picture) {
  const Flag idle = document == 0;
  const PICTURE::Blend blend =
    PICTURE::layer(picture, aimed(picture)).facts.blend;
  ::blended(page, PHOTO::TEXT::get(COMPOSITE::modes()[blend].name), idle);
  for (const STRING::Hot id : {OPACITY, FILL}) ::faded(page, id, idle);
}
