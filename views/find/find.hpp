// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <string_view>

#include "../../find.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::FIND {

using PHOTO::FIND::Entry;

constexpr STRING::Hot FIELD = "find.text", ROWS = "find.rows";
constexpr Whole MOST = 12;

struct Deed {
  String id;
  std::function<void()> act;
  Flag kept = true;
};

struct All {
  Vector<Entry> entries;
  Vector<Deed> deeds;
};

void add(All &all, Entry entry, Deed deed);

auto path(std::string_view menu) -> String;

auto also(const String &id) -> String;

void menus(All &all);

void runs(All &all);

void tools(All &all);

void blends(All &all);

void keys(All &all);

auto gathered() -> All;

void remember(const String &id);

auto recent(const All &all) -> Vector<Whole>;

struct Standing {
  String sought;
  All all;
  Vector<Whole> found;
};
auto standing() -> Standing &;

void seek();

void take(Whole row);

void lay(GUI::Handle page);

}  // namespace PHOTO::VIEWS::FIND
