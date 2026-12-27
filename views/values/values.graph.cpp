// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.histogram.hpp"
#include "../../session.hpp"
#include "values.chart.hpp"
#include "values.mixed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
namespace DRAWN = PHOTO::RECIPE::CHART;

constexpr STRING::Hot NAME = "graph", INK = "ink", PAPER = "paper";
constexpr STRING::Hot GHOST = "chart.ghost", GRID = "chart.grid";
constexpr STRING::Hot INKS[] = {
  "chart.red", "chart.green", "chart.blue", "chart.tone"};
constexpr Float AIR = 1.0f, TOP = 3.0f, LEVELS = 256.0f;

struct Before {
  Whole document = 0;
  COUNTED::Answer answer;
};
Before before;

auto followed(Whole document, const COUNTED::Answer &now) -> Flag {
  const Flag tries = *SURFACE::GET::trial(document) != '\0';
  if (!tries && now.exact) ::before = {document, now};
  return tries && ::before.document == document && ::before.answer.count &&
         ::before.answer.turn != now.turn;
}

auto heights(const RECIPE::Count &count, HISTOGRAM::View view)
  -> MIXED::Heights {
  return RECIPE::heights(HISTOGRAM::channel(count, view));
}

void drawn(
  DRAWN::Image &image, const DRAWN::Box &box, const RECIPE::Count &count,
  HISTOGRAM::View view, Flag ghost) {
  if (ghost)
    return DRAWN::columns(
      image, box, ::heights(count, view), CHART::ink(::GHOST));
  if (view == HISTOGRAM::COLOURS)
    return MIXED::columns(
      image, box, MIXED::heights(count),
      MIXED::inks(
        {CHART::ink(::INKS[0]), CHART::ink(::INKS[1]), CHART::ink(::INKS[2])},
        CHART::ink(::INKS[3])));
  const Flag own = view >= HISTOGRAM::RED && view <= HISTOGRAM::BLUE;
  DRAWN::columns(
    image, box, ::heights(count, view),
    CHART::ink(::INKS[own ? Whole(view - HISTOGRAM::RED) : 3]));
}

void ground(DRAWN::Image &image, const DRAWN::Box &whole, Float unit) {
  const Float edge = std::max(1.0f, std::floor(unit));
  const DRAWN::Box in{edge, edge, whole.w - edge * 2, whole.h - edge * 2};
  DRAWN::filled(image, whole, CHART::ink(::GRID));
  DRAWN::filled(image, in, CHART::ink(::PAPER));
  DRAWN::grid(image, in, 4, CHART::ink(::GRID));
}

void painted(
  DRAWN::Image &image, Float unit, const COUNTED::Answer &now,
  HISTOGRAM::View view, Flag ghost) {
  const DRAWN::Box whole{0, 0, Float(image.size.w), Float(image.size.h)};
  const Float air = std::max(1.0f, std::floor(::AIR * unit));
  const DRAWN::Box box{
    air, ::TOP * unit, whole.w - air * 2, whole.h - ::TOP * unit - air};
  ::ground(image, whole, unit);
  if (ghost) ::drawn(image, box, *::before.answer.count, view, true);
  if (now.count) ::drawn(image, box, *now.count, view, false);
  const Whole level = HISTOGRAM::level();
  if (level == NONE) return;
  const Float at = (Float(level) + 0.5f) / ::LEVELS * box.w;
  DRAWN::filled(
    image, {box.x + std::floor(at), 0, air, whole.h}, CHART::ink(::INK));
}

void laid(
  GFX::Pass &pass, const GFX::Viewport &place, const Standing &standing) {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  const auto view = HISTOGRAM::View(Whole(standing.values.front()));
  const COUNTED::Answer now = COUNTED::count(front, COUNTED::SHOWN);
  const Flag ghost = ::followed(front, now);
  const Whole turn = now.turn * 1024 + (ghost ? ::before.answer.turn : 0);
  CHART::lay(
    pass, place, ::NAME,
    CHART::stamp(turn, HISTOGRAM::level() + 1, standing.values),
    [&](DRAWN::Image &image, Float unit) {
      ::painted(image, unit, now, view, ghost);
    });
}

const Flag filed =
  VALUES::offer(Board{.name = HISTOGRAM::GRAPH, .lay = ::laid});

}  // namespace
