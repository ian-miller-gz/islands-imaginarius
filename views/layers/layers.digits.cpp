// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto paints() -> Flag {
  const SHEET::Sheet *own = ROSTER::GET::options().options;
  return own != nullptr && SHEET::number(*own, SHEET::OPACITY) != NONE;
}

auto taken(SHEET::Role role, Float value) -> Flag {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  const Flag fill = role == SHEET::FLOW;
  if (front == 0 || (!fill && role != SHEET::OPACITY) || ::paints())
    return false;
  LAYERS::fade(front, Whole(value), fill);
  return true;
}

const Flag filed = [] {
  OPTIONS::spare(::taken);
  return true;
}();

}  // namespace
