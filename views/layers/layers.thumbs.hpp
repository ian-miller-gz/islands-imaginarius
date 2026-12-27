// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <set>

#include "layers.internal.hpp"

namespace PHOTO::VIEWS::LAYERS {

void tinted(GFX::Pass &pass, const ROOM::Box &list);

}  // namespace PHOTO::VIEWS::LAYERS

namespace PHOTO::VIEWS::LAYERS::THUMBS {

auto squared(const GFX::Viewport &viewport) -> SURFACE::Rectangle;

constexpr Whole WIDE = 1024;
constexpr Float SIDE = 40.0f;

struct Slot {
  Whole document = 0, layer = 0;
  PICTURE::Face face = PICTURE::BODY;
  PICTURE::Size size;
  PICTURE::Window part;
  Flag stale = false;
  std::set<Whole> owed;
  Vector<Byte> cell;
  PICTURE::Colour worn;
  const void *tried = nullptr;
  Flag written = false;
  Whole seen = 0;
};

struct Store {
  Whole plate = 0;
  Whole side = 0;
  Whole turn = 0;
  Vector<Slot> slots;
};
auto store() -> Store &;

struct Row {
  Whole document = 0;
  const PICTURE::Layer &layer;
  Flag laid = true;
};

auto seated(const Row &row, PICTURE::Face face) -> Slot &;

auto found(Whole document, Whole layer, PICTURE::Face face) -> Whole;

auto corner(Whole slot) -> PICTURE::Cell;

auto showing() -> Vector<PICTURE::TREE::Line>;

auto plain(const PICTURE::Layer &layer, PICTURE::Face face) -> Flag;

void begin(Slot &slot, const PICTURE::Layer &layer);

auto part(const PICTURE::Layer &layer, PICTURE::Face face) -> PICTURE::Window;

auto close(const Slot &slot) -> Flag;

auto near(Slot &slot, const PICTURE::Layer &layer) -> Whole;

auto coarse(PICTURE::Size size) -> Whole;

auto halved(const Slot &slot, Whole level) -> const PICTURE::Picture *;

auto make(Slot &slot, const PICTURE::Layer &layer, Whole most) -> Whole;

}  // namespace PHOTO::VIEWS::LAYERS::THUMBS
