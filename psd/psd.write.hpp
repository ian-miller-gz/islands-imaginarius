// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.hpp"
#include "psd.marks.hpp"
#include "psd.rule.hpp"

namespace PHOTO::PSD {

struct Channel {
  Integer id = 0;
  Bytes bytes;
};

struct Record {
  Whole place = NONE;
  PICTURE::Facts facts;
  PICTURE::Layer wide;
  PICTURE::Cell from;
  PICTURE::Window box, veil;
  Vector<Block> blocks;
  Vector<Channel> channels;
};

struct Band {
  struct Rows {
    Bytes bytes, counts;
  };
  Vector<Rows> channels;
  Flag clear = false;
};

struct Work {
  PICTURE::Picture picture;
  Vector<Record> records;
  Vector<std::pair<Whole, Whole>> slots;
  Vector<Band> bands;
};

auto records(const PICTURE::Picture &picture) -> Vector<Record>;

auto blocks(const PICTURE::Layer &layer, const PICTURE::Facts &facts)
  -> Vector<Block>;
auto blocks(const String &bottom) -> Vector<Block>;

auto stated(const PICTURE::Layer &layer) -> Flag;

auto box(const PICTURE::Tiles &tiles) -> PICTURE::Window;

auto veiled(const PICTURE::Cover &cover) -> PICTURE::Window;

auto rows(
  const PICTURE::Tiles &tiles, Whole lane, const PICTURE::Window &window)
  -> Band::Rows;
auto rows(const PICTURE::Cover &cover, const PICTURE::Window &window)
  -> Band::Rows;

auto packed(const Record &record, Integer id) -> Bytes;

auto band(const Work &work, Whole number) -> Band;

void resources(Bytes &out, const Work &work, Flag clear);
void layers(Bytes &out, const Work &work, Flag clear);
void merged(Bytes &out, const Work &work, Flag clear);

void put(Bytes &out, const Block &block);

}  // namespace PHOTO::PSD
