// SPDX-License-Identifier: AGPL-3.0-or-later
#include "posed.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;

auto PHOTO::VIEWS::POSED::GET::standing() -> Flag {
  return state().document != 0;
}

auto PHOTO::VIEWS::POSED::GET::whose() -> STRING::Hot { return state().whose; }

auto PHOTO::VIEWS::POSED::GET::ready() -> Flag {
  return state().held != nullptr;
}

auto PHOTO::VIEWS::POSED::GET::held() -> const POSE::Held & {
  static const POSE::Held none;
  return ready() ? *state().held : none;
}

auto PHOTO::VIEWS::POSED::GET::by() -> PICTURE::Cell { return state().by; }

auto PHOTO::VIEWS::POSED::GET::moves() -> Flag { return !state().bent; }
