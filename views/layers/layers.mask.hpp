// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.tree.hpp"

namespace PHOTO::VIEWS::LAYERS::MASK {

using PICTURE::STACK::Veil;

constexpr STRING::Hot MENU = "layer.mask";
constexpr STRING::Hot LOADED = "act.selected";
constexpr STRING::Hot FILM = "Mask as a film";

void add(Whole document, Whole layer, Veil veil);

void pressed(Whole document, Whole layer, Flag hides);

void remove(Whole document, Whole layer);

void apply(Whole document, Whole layer);

void turn(Whole document, Whole layer);

void link(Whole document, Whole layer);

void load(
  Whole document, Whole layer, PICTURE::Face face, TOOLS::SELECT::Join join);

void look(Whole document, LENS::Kind kind);

auto ask(Whole document) -> Flag;

}  // namespace PHOTO::VIEWS::LAYERS::MASK
