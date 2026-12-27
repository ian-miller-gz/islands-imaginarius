// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "options.hpp"

namespace {
using namespace PHOTO::VIEWS;

const Flag filed = FACE::offer(
  FACE::Page{
    .name = OPTIONS::PLATE,
    .layout = OPTIONS::PLATE,
    .rank = FACE::OPTIONS - 1,
    .place = OPTIONS::placed,
    .panel = "options.plate.ground"});

}  // namespace

auto PHOTO::VIEWS::OPTIONS::placed() -> GFX::Viewport {
  return ROOM::placed(ROOM::GET::plan().options);
}

auto PHOTO::VIEWS::OPTIONS::headed(const ROSTER::Tool &tool) -> Head {
  const STRING::Hot mark = *tool.mark == '\0' ? tool.name : tool.mark;
  return {
    String("mark.") + mark, PHOTO::TEXT::get(String("tool.") + tool.name),
    tool.tipped && tips()};
}
