// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::SESSION::FILING {

constexpr STRING::Hot ENDING = ".photo", PNG = ".png";

enum Kind { OPENED, SAVED, EXPORTED };

enum Answer {
  DONE,
  STANDS,
  CHANGED,
  ABSENT,
  UNREADABLE,
  UNWRITABLE,
  FULL,
  BROKEN,
  ALIEN,
  DAMAGED,
  NEWER,
  LARGE,
  HALTED
};

struct Landed {
  Kind kind = OPENED;
  Answer answer = DONE;
  Whole document = 0;
  String path;
  Flag lost = false;
};

void turn();

void unnamed(const String &name);

void grounded(const String &name);

void open(const String &path);

void save(Whole document, const String &path, Flag replace);

auto ended(const String &path, STRING::Hot ending) -> String;

namespace GET {

auto landed() -> const Vector<Landed> &;

auto opening() -> Float;

auto working(Kind kind) -> Whole;

auto saving(Whole document) -> Flag;

auto unsaved(Whole document) -> Flag;

auto name(Whole document) -> String;

auto free(const String &wanted) -> String;

auto path(Whole document) -> String;

auto image(Whole document) -> String;

auto folder() -> String;

}  // namespace GET

}  // namespace PHOTO::SESSION::FILING
