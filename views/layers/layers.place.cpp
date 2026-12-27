// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::Cell;

constexpr Char DOT = '.';
constexpr Float SEAM = 4.0f;

struct Leaf {
  STRING::Hot name = "";
  Cell cell = LAYERS::NOWHERE;
};
constexpr Leaf LEAVES[] = {
  {"eye", LAYERS::EYE}, {"fold", LAYERS::FOLD}, {"effect", LAYERS::EFFECT}};

auto step(GUI::Handle page) -> Float {
  return GUI::GET::pitch(page, LAYERS::LIST) +
         GUI::GET::pad(page, LAYERS::LIST);
}

auto spot(GUI::Handle page) -> GUI::Position {
  const GUI::Position at = GUI::GET::spot(page);
  const GUI::Position from = GUI::GET::origin(page, LAYERS::LIST);
  return {at.x - from.x, at.y - from.y};
}

auto bare(GUI::Handle page, Whole line) -> Cell {
  if (line >= LAYERS::lines().size()) return LAYERS::NOWHERE;
  const PICTURE::TREE::Line &row = LAYERS::lines()[line];
  const PICTURE::Layer &layer = PICTURE::layer(LAYERS::shown(), row.layer);
  const LAYERS::Seats at = LAYERS::seats(layer, row.depth);
  const Float x = ::spot(page).x, side = LAYERS::THUMBS::SIDE;
  if (x >= at.thumb && x < at.thumb + side) return LAYERS::THUMB;
  if (layer.mask && x >= at.mask && x < at.mask + side) return LAYERS::VEIL;
  return LAYERS::TITLE;
}

auto seamed(GUI::Handle page) -> Whole {
  const Float y =
    ::spot(page).y / ::step(page) + Float(GUI::GET::first(page, LAYERS::LIST));
  const Float near = std::round(y);
  const Whole below = Whole(std::max(near, 0.0f));
  if (std::abs(y - near) * ::step(page) > ::SEAM) return NONE;
  return below == 0 || below >= LAYERS::lines().size() ? NONE : below - 1;
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::part(GUI::Handle page, const String &id) -> Part {
  const Whole first = GUI::GET::first(page, LIST);
  if (id == LIST) {
    const Whole place = Whole(std::max(::spot(page).y / ::step(page), 0.0f));
    return first + place < lines().size() ? Part{place, TITLE} : Part{};
  }
  const String head = String(LIST) + ::DOT;
  if (!id.starts_with(head)) return {};
  const String rest = id.substr(head.size());
  const Whole dot = rest.find(::DOT);
  const Whole place = STRING::number<Whole>(rest.substr(0, dot), NONE);
  if (place == NONE) return {};
  if (dot != String::npos)
    for (const auto &[name, cell] : ::LEAVES)
      if (rest.substr(dot + 1) == name) return {place, cell};
  return {place, ::bare(page, first + place)};
}

auto PHOTO::VIEWS::LAYERS::pressed(GUI::Handle page, const String &id)
  -> Press {
  const auto [place, cell] = part(page, id);
  if (place == NONE) return {};
  const Whole line = GUI::GET::first(page, LIST) + place;
  const GUI::Position at = GUI::GET::spot(page);
  const INPUT::Chord chord = GUI::GET::chorded(page);
  return {
    .document = SESSION::DOCUMENTS::GET::front(),
    .layer = layer(line),
    .cell = cell,
    .line = line,
    .seam = ::seamed(page),
    .from = at,
    .at = at,
    .opened = true,
    .control = chord.control,
    .shift = chord.shift,
    .alt = chord.alt};
}
