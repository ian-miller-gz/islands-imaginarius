// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <bit>
#include <utility>

#include "journal.fine.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

struct Own {
  Vector<Colour> colours;
  std::array<Byte, JOURNAL::PLACES> numbers;
};

auto owned(const Pixels &pixels, Own &own) -> Flag {
  Map<Word, Whole> numbers;
  Word last = ~std::bit_cast<Word>(pixels[0]);
  Whole number = 0;
  for (Whole place = 0; place < pixels.size(); ++place) {
    const Word colour = std::bit_cast<Word>(pixels[place]);
    if (colour != last) {
      const auto [found, made] = numbers.try_emplace(colour, numbers.size());
      number = found->second;
      if (made && numbers.size() > PALETTE::MOST) return false;
      if (made) own.colours.push_back(pixels[place]);
    }
    own.numbers[place] = Byte(number);
    last = colour;
  }
  return true;
}

void lessened(Own &own) {
  for (Whole place = own.numbers.size() - 1; place >= SIDE; --place)
    own.numbers[place] ^= own.numbers[place - SIDE];
}

auto numbered(Own &own) -> JOURNAL::Bytes {
  JOURNAL::Bytes packed;
  ::lessened(own);
  JOURNAL::BYTES::whole(packed, own.colours.size());
  JOURNAL::BYTES::raw(
    packed, own.colours.data(), own.colours.size() * JOURNAL::DEEP);
  JOURNAL::runs(packed, own.numbers.data(), own.numbers.size());
  return packed;
}

}  // namespace

void PHOTO::JOURNAL::tile(Bytes &out, const Pixels &pixels) {
  ::Own own;
  const Flag few = ::owned(pixels, own);
  if (few && own.colours.size() == 1) {
    BYTES::whole(out, ONE);
    return BYTES::raw(out, pixels.data(), DEEP);
  }
  Way way = FINE;
  Bytes packed = fine(pixels);
  if (Bytes other = few ? ::numbered(own) : Bytes{};
      few && other.size() <= packed.size()) {
    way = OWN;
    packed = std::move(other);
  }
  const Flag plain = packed.size() >= sizeof(Pixels);
  BYTES::whole(out, plain ? PLAIN : way);
  if (plain) return BYTES::raw(out, pixels.data(), sizeof(Pixels));
  BYTES::raw(out, packed.data(), packed.size());
}
