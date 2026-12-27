// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.places.hpp"

#include <cstdlib>

namespace {

constexpr STRING::Hot ENGINE = "/islands/", HOME = "HOME";

auto under(const String &root) -> String {
  return root.empty() ? root : root + ENGINE + PHOTO::SESSION::PLACES::NAME;
}

}  // namespace

auto PHOTO::SESSION::PLACES::GET::state() -> String {
  return ::under(COMMON::PLATFORM::state());
}

auto PHOTO::SESSION::PLACES::GET::data() -> String {
  return ::under(COMMON::PLATFORM::data());
}

auto PHOTO::SESSION::PLACES::GET::home() -> String {
  const STRING::Hot home = std::getenv(::HOME);
  return home == nullptr ? String() : String(home);
}
