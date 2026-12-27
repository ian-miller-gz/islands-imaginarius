// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../picture.hpp"

namespace PHOTO::EXPORT {

using Part = std::function<Flag(Whole part)>;
using Share = std::function<Flag(Whole parts, const Part &part)>;

constexpr Whole BAND = 64;

struct Look {
  PICTURE::Size size;
  Float dots = 72.0f;
  Whole quality = 90;
  Flag clear = false;
  Vector<PICTURE::Colour> colours;
};

struct Writer {
  std::function<Flag(
    const Vector<PICTURE::Colour> &rows, const Share &share, Vector<Byte> &out)>
    add;
  std::function<Flag(const Share &share, Vector<Byte> &out)> end;
};

struct Format {
  STRING::Hot name = "", title = "", ending = "";
  Whole rank = 0, widest = 0;
  Flag clear = false, quality = false;
  auto (*begin)(const Look &look) -> Writer = nullptr;
  auto (*layered)(
    const PICTURE::Picture &picture, const Share &share, Vector<Byte> &out)
    -> Flag = nullptr;
  auto (*able)() -> Flag = nullptr;
  STRING::Hot also = "";
  auto (*lost)(const PICTURE::Picture &picture) -> Flag = nullptr;
};

auto offer(const Format &format) -> Flag;

auto formats() -> const Vector<Format> &;

auto format(const String &name) -> const Format *;

auto ended(const String &ending) -> const Format *;

}  // namespace PHOTO::EXPORT
