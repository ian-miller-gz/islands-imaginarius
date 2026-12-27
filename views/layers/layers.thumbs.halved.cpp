// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::LAYERS::THUMBS;
namespace THUMB = COMPOSITE::THUMB;

constexpr Whole LARGE = 1000;
constexpr Whole TWICE = 2;

struct Asked {
  Whole turn = 0;
  const COMPOSITE::Levels *levels = nullptr;
};
Asked asked;

}  // namespace

auto PHOTO::VIEWS::LAYERS::THUMBS::coarse(PICTURE::Size size) -> Whole {
  if (std::max(size.w, size.h) <= ::LARGE) return 0;
  const Whole side = store().side;
  for (Whole level = COMPOSITE::HALVES; level > 0; --level) {
    const PICTURE::Size half = COMPOSITE::halved(size, level);
    if (
      std::max(half.w, half.h) >= side * ::TWICE &&
      THUMB::fit(half, side) == THUMB::fit(size, side))
      return level;
  }
  return 0;
}

auto PHOTO::VIEWS::LAYERS::THUMBS::halved(const Slot &slot, Whole level)
  -> const PICTURE::Picture * {
  if (::asked.turn != store().turn)
    ::asked = {
      store().turn, SURFACE::followed(slot.document, coarse(slot.size))};
  return ::asked.levels == nullptr ? nullptr : &::asked.levels->pictures[level];
}
