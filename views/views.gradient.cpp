// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.gradient.hpp"

#include <algorithm>

namespace {

auto chosen() -> PHOTO::VIEWS::GRADIENT::Choice & {
  static PHOTO::VIEWS::GRADIENT::Choice one;
  return one;
}

}  // namespace

void PHOTO::VIEWS::GRADIENT::choose(const Choice &choice) {
  ::chosen() = choice;
  ::chosen().opacity = std::clamp<Whole>(choice.opacity, 1, 100);
}

auto PHOTO::VIEWS::GRADIENT::GET::choice() -> const Choice & {
  return ::chosen();
}
