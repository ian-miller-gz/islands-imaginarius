// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recover.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole AFTER = 410;

void raised() {
  SESSION::RECOVER::look();
  RECOVER::raise({.mode = RECOVER::LIST}, RECOVER::DOOR);
}

const Flag filed = MENU::offer(
  {.menu = "file", .id = "recover.files", .rank = ::AFTER, .act = ::raised});

}  // namespace
