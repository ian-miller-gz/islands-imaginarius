// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWPORT::Point;

constexpr STRING::Hot NAME = "piece";
constexpr STRING::Hot MOVED = "piece move <x> <y> [<frames>]";
constexpr Whole ACROSS = 2, DOWN = 3, FRAMES = 4;

void moved(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::FRAMES && said.size() != ::FRAMES + 1)
    return COMMANDS::refused(session, ::MOVED);
  const PICTURE::Cell by{
    STRING::number<Integer>(said[::ACROSS]),
    STRING::number<Integer>(said[::DOWN])};
  const Whole frames =
    said.size() > ::FRAMES ? STRING::number<Whole>(said[::FRAMES]) : 1;
  Vector<Point> places;
  for (Whole step = 0; step <= frames; ++step)
    places.push_back(
      {Float(Integer(step) * by.x) / Float(frames),
       Float(Integer(step) * by.y) / Float(frames)});
  ROSTER::take("move");
  if (!PRESS::feed(places, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

const Flag filed = COMMANDS::offer({::NAME, "move", ::MOVED, ::moved});

}  // namespace
