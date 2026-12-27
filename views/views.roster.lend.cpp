// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.roster.hpp"

namespace {

const PHOTO::VIEWS::ROSTER::Tool *lent = nullptr;

}  // namespace

void PHOTO::VIEWS::ROSTER::lend(const Tool *act) { ::lent = act; }

auto PHOTO::VIEWS::ROSTER::GET::lent() -> Flag { return ::lent != nullptr; }

auto PHOTO::VIEWS::ROSTER::GET::options() -> const Tool & {
  return ::lent == nullptr ? hand() : *::lent;
}
