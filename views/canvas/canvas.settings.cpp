// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "canvas.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace VALUES = SESSION::VALUES;

const Flag filed = VALUES::offer(
  VALUES::flagged<CANVAS::GET::zooming, CANVAS::zooming>("wheel", false));

}  // namespace
