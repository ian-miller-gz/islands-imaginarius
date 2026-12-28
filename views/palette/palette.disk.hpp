// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "palette.internal.hpp"

namespace PHOTO::VIEWS::PALETTE::STORE {

struct Told {
  SESSION::FILING::Answer answer = SESSION::FILING::DONE;
  String path;
  PHOTO::PALETTE::Palette palette;
  Whole left = 0;
};
using Tell = std::function<void(const Told &told)>;

void fetch(const String &path, const Tell &tell);

void write(
  const String &path, const PHOTO::PALETTE::Palette &palette, Flag replace,
  const Tell &tell);

}  // namespace PHOTO::VIEWS::PALETTE::STORE
