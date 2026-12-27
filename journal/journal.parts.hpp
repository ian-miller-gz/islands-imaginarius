// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.pen.hpp"
#include "journal.record.hpp"

namespace PHOTO::JOURNAL::PARTS {

enum Part {
  SIZE = 1,
  CELL = 2,
  NEXT = 4,
  STACK = 8,
  SELECTION = 16,
  PIECE = 32,
  PALETTE = 64,
  NOTES = 128
};
constexpr Whole ALL = 255;

enum Own {
  FACTS = 1,
  TILES = 2,
  FORM = 4,
  MASK = 8,
  RULE = 16,
  EFFECTS = 32,
  BEYOND = 64,
  WHOLLY = 127
};

enum Lie { FLIPPED = 1, COVER = 2, CHOSEN = 4, MOVED = 8 };

enum Named { NOTHING, WRITTEN, KNOWN };

struct Known {
  Vector<PICTURE::Tiles> tables;
  Vector<PICTURE::Selection> masks;
};

auto known(const PICTURE::Picture &before) -> Known;

struct Making {
  Pen &pen;
  Bytes &out;
  Known known;
};
void made(Pen &pen, const Step &step);
void made(Pen &pen, const Walk &walk);

void add(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

void table(
  Making &making, const PICTURE::Tiles &old, const PICTURE::Tiles &tiles);

auto numbered(Pen &pen, const PICTURE::Tile &tile) -> Whole;
auto numbered(Pen &pen, const PICTURE::Shade &shade) -> Whole;

void cover(
  Making &making, const PICTURE::Selection &old, const PICTURE::Selection &now);

void rule(Making &making, const PICTURE::Rule &rule);

void name(Bytes &out, const String &name);
void number(Bytes &out, Float value);

void facts(Bytes &out, const PICTURE::Facts &facts);
void notes(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

void layers(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

void piece(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after);

}  // namespace PHOTO::JOURNAL::PARTS
