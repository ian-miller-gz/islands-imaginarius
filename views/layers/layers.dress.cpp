// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.lit.hpp"
#include "layers.marks.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Facts;
using PICTURE::Layer;

constexpr STRING::Hot ON = "layer.on", OFF = "layer.off";
constexpr Float IN = 2.0f;

struct Row {
  GUI::Handle page;
  String id;
  const PICTURE::Picture &picture;
  const Layer &layer;
  LAYERS::Seats at;
};

void eyed(const Row &row) {
  const Flag on = row.layer.facts.shown;
  const Flag seen = PICTURE::TREE::shown(row.picture, row.layer);
  const String eye = row.id + ".eye", mark = eye + ".mark";
  GUI::set(
    row.page, eye.c_str(),
    GUI::Style{LAYERS::lit(row.layer, false) ? "layer.lit" : "entry"});
  GUI::set(row.page, mark.c_str(), GUI::Style{seen ? ::ON : ::OFF});
  GUI::set(row.page, mark.c_str(), GUI::Image{on ? "mark.eye" : "mark.hidden"});
}

void ended(const Row &row) {
  const Facts &facts = row.layer.facts;
  const Flag some = facts.clear || facts.paint || facts.place;
  const Flag locked = facts.locked || some;
  const String lock = row.id + ".lock", effect = row.id + ".effect";
  GUI::set(row.page, lock.c_str(), GUI::Visibility{locked});
  GUI::set(
    row.page, lock.c_str(),
    GUI::Style{
      LAYERS::lit(row.layer, true) ? "refused"
      : facts.locked               ? ::ON
                                   : ::OFF});
  GUI::set(
    row.page, effect.c_str(), GUI::Visibility{!row.layer.effects.empty()});
  GUI::set(
    row.page, effect.c_str(),
    GUI::Position{::IN - LAYERS::EAST - (locked ? LAYERS::SIGN : 0.0f), 0.0f});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::dress(
  GUI::Handle page, Whole place, const PICTURE::Picture &picture,
  const PICTURE::TREE::Line &line) {
  const Layer &layer = PICTURE::layer(picture, line.layer);
  const Row row{
    page, GET::seat(place), picture, layer, seats(layer, line.depth)};
  ::eyed(row);
  marked(page, row.id, picture, line);
  titled(page, row.id, picture, layer, row.at.name);
  ::ended(row);
}
