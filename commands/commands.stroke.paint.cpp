// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <format>
#include <utility>

#include "../session.hpp"
#include "../views.hpp"
#include "../work.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace STROKE = TOOLS::STROKE;
using Clock = std::chrono::steady_clock;

constexpr STRING::Hot NAME = "stroke", OWNER = "stroke.paint";
constexpr STRING::Hot PAINT =
  "stroke paint <size> <hardness> <flow> <opacity> <x> <y> [<x> <y>...]";
constexpr Whole SIZE = 2, HARD = 3, FLOW = 4, OPACITY = 5, FIRST = 6;
constexpr Whole WALKED = 105;
constexpr Float SHARE = 0.005f, CENT = 100.0f;

struct Hand {
  std::shared_ptr<STROKE::Stroke> stroke;
  Vector<STROKE::Place> places;
  Whole at = 0, frames = 0;
  Float most = 0, sum = 0;
};
Hand hand;

void walked() {
  Hand &now = ::hand;
  if (!now.stroke) return;
  if (TRIAL::GET::whose() != ::OWNER) return void(now.stroke.reset());
  const Clock::time_point from = Clock::now();
  if (now.at < now.places.size())
    STROKE::reach(*now.stroke, now.places[now.at++]);
  const PICTURE::Picture &drawn =
    STROKE::turn(*now.stroke, WORK::CREW::share(::SHARE));
  const std::chrono::duration<Float, std::milli> took = Clock::now() - from;
  now.most = std::max(now.most, took.count());
  now.sum += took.count();
  ++now.frames;
  TRIAL::show(PICTURE::Picture(drawn));
  if (now.at < now.places.size() || STROKE::owed(*now.stroke) > 0) return;
  TRIAL::land(PICTURE::LAID, "act.laid");
  now.stroke.reset();
}

void begun(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::FIRST + 2 || said.size() % 2 != 0)
    return COMMANDS::refused(session, ::PAINT);
  if (TRIAL::open(SESSION::DOCUMENTS::GET::front(), ::OWNER) != TRIAL::OPEN)
    return COMMANDS::refused(session, "the picture is not free");
  const auto part = [&](Whole at) { return STRING::number<Float>(said[at]); };
  const auto byte = [&](Whole at) {
    const Float share = std::clamp(part(at) / ::CENT, 0.0f, 1.0f);
    return PICTURE::Channel(share * Float(PHOTO::PALETTE::WHOLE) + 0.5f);
  };
  const TOOLS::Paint paint{
    .source = TOOLS::plain(SESSION::COLOURS::GET::first()),
    .opacity = byte(::OPACITY)};
  ::hand = {};
  ::hand.stroke = STROKE::begin(
    TRIAL::GET::before(), {.size = part(::SIZE), .hardness = part(::HARD)},
    paint, byte(::FLOW));
  for (Whole at = ::FIRST; at < said.size(); at += 2)
    ::hand.places.push_back({part(at), part(at + 1)});
}

void told(SHELL::Session &session) {
  const auto &[stroke, places, at, frames, most, sum] = ::hand;
  session.print(
    std::format(
      "stroke {} frames {} mean {:.2f} ms most {:.2f} ms",
      stroke ? "drawing" : "landed", frames,
      sum / Float(std::max(frames, Whole{1})), most));
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::OWNER, .stage = TURN, .rank = ::WALKED, .turn = ::walked}) &&
  COMMANDS::offer({::NAME, "paint", ::PAINT, ::begun}) &&
  COMMANDS::offer({::NAME, "told", "Prints what the last one took", ::told});

}  // namespace
