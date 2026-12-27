// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::FIND {

struct Entry {
  String text, also, path, key;
  Flag able = true;
  Whole number = 0;
};

auto score(const Entry &entry, const String &sought) -> Whole;

auto found(
  const Vector<Entry> &entries, const String &sought,
  const Vector<Whole> &recent) -> Vector<Whole>;

}  // namespace PHOTO::FIND
