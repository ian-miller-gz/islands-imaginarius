// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <utility>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float FRAME = 0.006f, LEAST = 0.0002f;

struct Spent {
  Whole frame = 0;
  double seconds = 0.0, since = 0.0;
};
Spent spent;

void turned() {
  const Whole now = TEXTURE::GET::frame();
  if (std::exchange(::spent.frame, now) != now) ::spent.seconds = 0.0;
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::moment() -> double {
  const auto now = std::chrono::steady_clock::now().time_since_epoch();
  return std::chrono::duration<double>(now).count();
}

PHOTO::VIEWS::SURFACE::Purse::Purse() : since(moment()) {
  ::turned();
  ::spent.since = since;
}

PHOTO::VIEWS::SURFACE::Purse::~Purse() {
  ::spent.seconds += moment() - since;
  ::spent.since = 0.0;
}

auto PHOTO::VIEWS::SURFACE::left() -> Float {
  const double open = ::spent.since == 0.0 ? 0.0 : moment() - ::spent.since;
  return std::max(::FRAME - Float(::spent.seconds + open), ::LEAST);
}
