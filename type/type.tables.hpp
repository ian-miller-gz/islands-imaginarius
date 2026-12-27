// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.fonts.hpp"

namespace PHOTO::FONTS::TABLES {

struct Table {
  Whole from = 0, count = 0;
};

struct List {
  Table names, system, letters;
  Whole start = 0;
};

auto two(const Vector<Byte> &bytes, Whole at) -> Whole;

auto four(const Vector<Byte> &bytes, Whole at) -> Whole;

auto pairs(const Vector<Byte> &bytes, Whole from, Whole count) -> String;

auto singles(const Vector<Byte> &bytes, Whole from, Whole count) -> String;

auto lists(const String &path) -> Vector<List>;

auto bytes(const String &path, const Table &table) -> Vector<Byte>;

}  // namespace PHOTO::FONTS::TABLES
