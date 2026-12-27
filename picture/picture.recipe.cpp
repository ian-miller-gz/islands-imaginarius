// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include <bit>
#include <cstring>

#include "../cartridge.hpp"
#include "picture.recipe.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Float FULL = PALETTE::WHOLE, PART = 1.0f / FULL;

constexpr Whole COUNT = SIDE * 4;
constexpr Word LOW = 0xff;
constexpr Whole GREEN = 8, BLUE = 16, ALPHA = 24;

using Row = std::array<Word, COUNT>;
static_assert(std::endian::native == std::endian::little);

[[gnu::always_inline]] inline auto byte(Float value) -> Word {
  const Float least = value > 0.0f ? value : 0.0f;
  const Float held = least < 1.0f ? least : 1.0f;
  return Word(std::int32_t(held * ::FULL + 0.5f));
}

void taken(const Row &row, Whole below, Float *to) {
#pragma GCC ivdep
  for (Whole at = 0; at < COUNT; ++at)
    to[at] = Float(std::int32_t(row[at] >> below & ::LOW)) * ::PART;
}

}  // namespace

auto PHOTO::PICTURE::Recipe::operator==(const Recipe &other) const -> Flag {
  return name == other.name && values == other.values && words == other.words;
}

void PHOTO::PICTURE::load(const Colour *from, Strip &strip) {
  ::Row row;
  std::memcpy(row.data(), from, sizeof(row));
  ::taken(row, 0, strip.red.data());
  ::taken(row, ::GREEN, strip.green.data());
  ::taken(row, ::BLUE, strip.blue.data());
  ::taken(row, ::ALPHA, strip.alpha.data());
}

void PHOTO::PICTURE::store(const Strip &strip, Colour *to) {
  const Float *red = strip.red.data(), *green = strip.green.data();
  const Float *blue = strip.blue.data(), *over = strip.alpha.data();
  ::Row row;
#pragma GCC ivdep
  for (Whole at = 0; at < COUNT; ++at) {
    const Word alpha = ::byte(over[at]);
    const Word seen = alpha != 0 ? ~Word{0} : Word{0};
    row[at] = (::byte(red[at]) | ::byte(green[at]) << ::GREEN |
               ::byte(blue[at]) << ::BLUE | alpha << ::ALPHA) &
              seen;
  }
  std::memcpy(to, row.data(), sizeof(row));
}
