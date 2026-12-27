// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>

#include "export.png.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::EXPORT::PNG;

constexpr Whole EIGHT = 8, NUMBER = 32, NAME = 4;
constexpr Whole DEEP = 8, GAMMA = 45455;
constexpr STRING::Cold SIGN = "\x89PNG\r\n\x1A\n";

auto byte(uint8_t value) -> Byte { return std::bit_cast<Byte>(value); }

}  // namespace

void PHOTO::EXPORT::PNG::number(Vector<Byte> &bytes, Whole value) {
  for (Whole count = ::NUMBER; count > 0; count -= ::EIGHT)
    bytes.push_back(::byte(uint8_t(value >> (count - ::EIGHT) & 0xFF)));
}

void PHOTO::EXPORT::PNG::chunk(
  Vector<Byte> &file, STRING::Hot name, const Vector<Byte> &bytes) {
  number(file, bytes.size());
  file.insert(file.end(), name, name + ::NAME);
  file.insert(file.end(), bytes.begin(), bytes.end());
  number(
    file, PICTURE::checksum(
            bytes.data(), bytes.size(), PICTURE::checksum(name, ::NAME)));
}

void PHOTO::EXPORT::PNG::headed(
  Vector<Byte> &file, PICTURE::Size size, Kind kind) {
  file.insert(file.end(), ::SIGN.begin(), ::SIGN.end());
  Vector<Byte> bytes, gamma;
  number(bytes, size.w);
  number(bytes, size.h);
  for (const Whole each : {::DEEP, Whole{kind}, Whole{}, Whole{}, Whole{}})
    bytes.push_back(Byte(each));
  chunk(file, "IHDR", bytes);
  chunk(file, "sRGB", {Byte{}});
  number(gamma, ::GAMMA);
  chunk(file, "gAMA", gamma);
}

void PHOTO::EXPORT::PNG::coloured(
  Vector<Byte> &file, const Vector<PICTURE::Colour> &all) {
  Vector<Byte> colours, opaque;
  for (const PICTURE::Colour &colour : all) {
    for (const PICTURE::Channel each : {colour.red, colour.green, colour.blue})
      colours.push_back(::byte(each));
    if (colour.alpha != PALETTE::WHOLE) opaque.push_back(::byte(colour.alpha));
  }
  chunk(file, "PLTE", colours);
  if (!opaque.empty()) chunk(file, "tRNS", opaque);
}
