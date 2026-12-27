// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "brush.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::Engine;
using STROKE::Press;
using TOOLS::STROKE::Tip;
namespace HANDS = SESSION::COLOURS::GET;

auto painted(const Press &press, STRING::Hot tool) -> TOOLS::Paint {
  const Whole mode = Whole(OWN::value(tool, "mode"));
  const Flag behind = mode == OWN::FIELDS::BEHIND;
  const Flag under = behind && press.picture.face == PICTURE::BODY;
  return {
    .source = TOOLS::plain(HANDS::first()),
    .manner = under ? TOOLS::BEHIND : TOOLS::OVER,
    .blend = behind ? PICTURE::NORMAL : PICTURE::Blend(mode),
    .opacity = STROKE::part(OWN::value(tool, "opacity"))};
}

template <const STRING::Hot &TOOL>
auto begun(const Press &press) -> Engine {
  return STROKE::engine(
    press, ::painted(press, TOOL), OWN::value(TOOL, "flow"));
}

auto filled(const PICTURE::Picture &picture) -> Flag {
  return picture.face != PICTURE::BODY ||
         PICTURE::layer(picture, picture.aimed).facts.clear;
}

auto restored(const Press &press) -> Engine {
  const TOOLS::Source past = BRUSH::past(press);
  if (!past) {
    FOOT::note(FOOT::TOLD, "note.past");
    return {};
  }
  Engine engine = STROKE::engine(
    press,
    {.source = past,
     .manner = TOOLS::REPLACE,
     .opacity = STROKE::part(OWN::value(BRUSH::ERASER, "opacity"))},
    OWN::value(BRUSH::ERASER, "flow"));
  engine.act = "act.past";
  return engine;
}

auto erased(const Press &press) -> Engine {
  if (press.alt || OWN::value(BRUSH::ERASER, "past") > 0.0f)
    return ::restored(press);
  const Flag filled = ::filled(press.picture);
  constexpr PICTURE::Colour WHOLE{.alpha = PHOTO::PALETTE::WHOLE};
  return STROKE::engine(
    press,
    {.source = TOOLS::plain(filled ? HANDS::second() : WHOLE),
     .manner = filled ? TOOLS::OVER : TOOLS::ERASE,
     .opacity = STROKE::part(OWN::value(BRUSH::ERASER, "opacity"))},
    OWN::value(BRUSH::ERASER, "flow"));
}

const Flag filed =
  STROKE::offer(
    {.tool = BRUSH::WIDE, .act = "act.brush", .begin = ::begun<BRUSH::WIDE>}) &&
  STROKE::offer(
    {.tool = BRUSH::PENCIL,
     .act = "act.pencil",
     .begin = ::begun<BRUSH::PENCIL>,
     .tip = [] { return STROKE::tip(BRUSH::PENCIL, true); }}) &&
  STROKE::offer(
    {.tool = BRUSH::ERASER,
     .act = "act.eraser",
     .begin = ::erased,
     .alt = true,
     .tip = [] {
       return STROKE::tip(
         BRUSH::ERASER, OWN::value(BRUSH::ERASER, "kind") > 0.0f);
     }});

}  // namespace
