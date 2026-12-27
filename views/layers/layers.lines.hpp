// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PHOTO::VIEWS::LAYERS {

auto lines() -> const Vector<PICTURE::TREE::Line> &;

void lined();

auto line(Whole layer) -> Whole;

auto layer(Whole line) -> Whole;

void fold(Whole document, Whole group, Flag deep);

void unfold(Whole document, Whole layer);

struct Seats {
  Float fold = 0.0f, thumb = 0.0f, mask = 0.0f, name = 0.0f;
};
auto seats(const PICTURE::Layer &layer, Whole depth) -> Seats;

void dress(
  GUI::Handle page, Whole place, const PICTURE::Picture &picture,
  const PICTURE::TREE::Line &line);

struct Part {
  Whole place = NONE;
  Cell cell = NOWHERE;
};
auto part(GUI::Handle page, const String &id) -> Part;

auto pressed(GUI::Handle page, const String &id) -> Press;

auto picked(const PICTURE::Picture &picture, Whole layer) -> Flag;

void choose(
  Whole document, Whole aimed, const Vector<Whole> &chosen, PICTURE::Face face);

}  // namespace PHOTO::VIEWS::LAYERS
