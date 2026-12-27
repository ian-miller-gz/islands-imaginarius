// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace PANEL = VIEWS::LAYERS::GET;

constexpr STRING::Hot NONE = "none";
constexpr STRING::Hot FORMS[] = {"pixels", "group", "adjustment",
                                 "fill",   "type",  "shape"};

auto said(Flag flag) -> STRING::Hot { return flag ? "yes" : "no"; }

auto blended(PICTURE::Blend blend) -> String {
  const String id = COMPOSITE::modes()[blend].name;
  return id.substr(id.find('.') + 1);
}

auto drawn(const PICTURE::Tiles &tiles) -> Whole {
  Whole count = 0;
  for (Whole tile = 0; tile < PICTURE::tiles(tiles.size); ++tile)
    if (const PICTURE::Tile &one = PICTURE::at(tiles, tile))
      count += Whole(std::ranges::count_if(*one, [](PICTURE::Colour pixel) {
        return pixel.alpha != 0;
      }));
  return count;
}

auto masked(const PICTURE::Layer &layer) -> STRING::Hot {
  if (!layer.mask) return "";
  return layer.facts.masked ? " masked" : " mask off";
}

auto lit(const PICTURE::Picture &picture) -> String {
  const auto &[taker, first, layer, lock, carried] = PANEL::told();
  if (layer == 0) return ::NONE;
  return std::format(
    "{} {}", lock ? "lock" : "eye", PICTURE::layer(picture, layer).facts.name);
}

void rows(SHELL::Session &session, const PICTURE::Picture &picture) {
  for (Whole row = 0; row < picture.layers.size(); ++row) {
    const Whole number = PICTURE::STACK::layer(picture, row);
    const PICTURE::Layer &layer = PICTURE::layer(picture, number);
    const PICTURE::Facts &facts = layer.facts;
    session.print(
      std::format(
        "row {} {} shown {} locked {} opacity {} {} pixels {} depth {} {}{}{} "
        "effects {}",
        row, facts.name, ::said(facts.shown), ::said(facts.locked),
        facts.opacity, ::blended(facts.blend), ::drawn(layer.tiles),
        PICTURE::TREE::depth(picture, number), ::FORMS[layer.form],
        facts.clipped ? " clipped" : "", ::masked(layer),
        layer.effects.size()));
  }
}

void stated(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  const PICTURE::Picture &shown = VIEWS::SURFACE::GET::shown(front);
  const STRING::Hot taker = PANEL::told().taker;
  const String &note = VIEWS::FOOT::GET::note();
  session.print(
    std::format(
      "layers {} aimed {} first {} edits {} digest {:08x} shown {:08x} taker "
      "{} lit {} note {}",
      shown.layers.size(),
      PICTURE::layer(document.picture, document.picture.aimed).facts.name,
      PANEL::told().first, document.history.count,
      PICTURE::digest(document.picture), COMPOSITE::digest(shown),
      *taker == '\0' ? ::NONE : taker, ::lit(shown),
      note.empty() ? ::NONE : note.c_str()));
  ::rows(session, shown);
}

const Flag offered =
  COMMANDS::offer({"layers", "", "Prints the layers", ::stated});

}  // namespace
