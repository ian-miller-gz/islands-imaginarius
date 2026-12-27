// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../raised/raised.canvas.hpp"
#include "split.hpp"

namespace {
using namespace PHOTO::VIEWS;

const Flag filed = RAISED::offer(
  [] { return ROOM::boxed(SPLIT::GET::body(SPLIT::GET::focus())); });

}  // namespace
