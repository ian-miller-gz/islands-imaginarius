// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "../../tools.hpp"
#include "pick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace HANDS = SESSION::COLOURS;

auto once(SEARCH::Reader read) -> SEARCH::Reader {
  const auto held = std::make_shared<Map<Whole, Tile>>();
  return [held, read = std::move(read)](Whole tile) {
    const auto [at, fresh] = held->try_emplace(tile);
    if (fresh) at->second = read(tile);
    return at->second;
  };
}

}  // namespace

auto PHOTO::VIEWS::PICK::found(const Picture &picture, Cell from, Cell to)
  -> std::optional<Colour> {
  const auto &[side, aimed] = GET::choice();
  const auto read = ::once(COMPOSITE::reader(picture, !aimed));
  const Vector<Cell> cells = line(from, to);
  for (const Cell cell : cells | std::views::reverse)
    if (const auto mean = TOOLS::PICK::sampled(read, picture.size, cell, side))
      return mean;
  return std::nullopt;
}

auto PHOTO::VIEWS::PICK::worn(const Pulling &pulling) -> Colour {
  if (pulling.window) return COLOUR::GET::trial();
  return pulling.hand == COLOUR::SECOND ? HANDS::GET::second()
                                        : HANDS::GET::first();
}

void PHOTO::VIEWS::PICK::give(const Pulling &pulling, Colour colour) {
  if (pulling.window) {
    if (COLOUR::GET::standing()) COLOUR::give(colour);
  } else if (pulling.hand == COLOUR::SECOND) {
    HANDS::second(colour);
  } else {
    HANDS::first(colour);
  }
}
