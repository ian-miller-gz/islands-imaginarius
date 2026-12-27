// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "psd.read.file.hpp"
#include "psd.rule.hpp"

namespace PHOTO::PSD {

struct Lane {
  Integer id = 0;
  Whole size = 0;
  Body data;
};

struct Entry {
  PICTURE::Window room, veil;
  Vector<Lane> lanes;
  PICTURE::Facts facts;
  Flag veiled = false, turned = false;
  PICTURE::Channel rest = 0;
  Whole section = 0;
  PICTURE::Rule rule;
  Vector<PICTURE::Rule> effects;
  Flag cut = false;
  Flag old = false;
  Flag styled = false;
  Flag near = false;
  Flag bent = false;
  Flag lost = false;
};

struct Entries {
  Vector<Entry> all;
  Flag clear = false;
  Flag good = true;
};
auto entries(const File &file) -> Entries;

auto entry(Body &body) -> Entry;

void blocked(Entry &entry, const String &key, Body body);

auto seen(const PICTURE::Window &room, PICTURE::Size size) -> PICTURE::Window;

auto kept(const Entry &entry, PICTURE::Size size) -> PICTURE::Window;

auto passed(const Entry &entry, PICTURE::Size size) -> Flag;

auto drawn(
  const File &file, const Entry &entry, const Share &share,
  PICTURE::Layer &layer) -> Flag;

auto tiled(
  PICTURE::Size size, const PICTURE::Window &seen,
  const std::array<Plane, 4> &planes, const Share &share) -> PICTURE::Tiles;
auto shaded(
  PICTURE::Size size, const PICTURE::Window &seen, const Plane &plane,
  PICTURE::Channel rest) -> PICTURE::Cover;

struct Grown {
  Vector<PICTURE::Layer> layers;
  Vector<Whole> from;
  Flag lost = false;
  Whole next = 1;
};
auto grown(const Vector<Entry> &entries) -> Grown;

auto flat(const File &file, Flag clear, const Share &share, Read &read) -> Flag;

void saved(const File &file, const Notes &notes, Flag clear, Read &read);

}  // namespace PHOTO::PSD
