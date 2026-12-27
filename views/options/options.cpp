// SPDX-License-Identifier: AGPL-3.0-or-later
#include "options.hpp"

#include <algorithm>
#include <string_view>

#include "../../text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROSTER::Tool;

constexpr Whole ASKED = 10;
constexpr Float END = 8.0f;

struct Made {
  String tool;
  const SHEET::Sheet *sheet = nullptr;
  Flag tipped = false, dark = false;
  Whole told = NONE;
  Float room = -1.0f;
  Flag barred = true;
  String text;
};
Made made;
VALUES::Standing standing;

auto room() -> Float { return ROOM::GET::plan().options.w; }

auto fresh(const Tool &tool) -> Flag {
  return ::made.tool == tool.name && ::made.sheet == tool.options &&
         ::made.tipped == (tool.tipped && OPTIONS::tips()) &&
         ::made.dark == FACE::GET::dark() &&
         ::made.told == PHOTO::TEXT::GET::generation() &&
         ::made.room == ::room();
}

void make(const Tool &tool) {
  const OPTIONS::Head head = OPTIONS::headed(tool);
  const SHEET::Sheet *sheet = tool.options;
  const SHEET::Frame frame =
    sheet ? OPTIONS::fitted(*sheet, ::room() - OPTIONS::from(head) - ::END)
          : SHEET::Frame{.line = true};
  const String text = OPTIONS::page(
    head, sheet ? SHEET::page(*sheet, frame, VIEWS::TEXT::said) : String());
  const Flag dark = FACE::GET::dark();
  const Flag other = text != ::made.text || dark != ::made.dark;
  ::made = {
    tool.name, sheet, head.tipped, dark, PHOTO::TEXT::GET::generation(),
    ::room(), frame.bars, text};
  if (other) FACE::give(OPTIONS::NAME, {text.begin(), text.end()});
}

void turned() {
  if (::room() <= 0.0f) return;
  const Tool &tool = ROSTER::GET::options();
  if (!::fresh(tool)) ::make(tool);
  OPTIONS::press(FACE::GET::page(OPTIONS::NAME));
  if (tool.options == nullptr || tool.got == nullptr) return;
  ::standing.values = tool.got();
  const VALUES::Told told =
    VALUES::turn(OPTIONS::NAME, *tool.options, ::standing);
  if (told != VALUES::STILL && tool.set != nullptr) tool.set(::standing.values);
  VALUES::loosen(OPTIONS::NAME, *tool.options);
  if (::standing.acted != NONE && tool.act != nullptr) tool.act(::standing.acted);
}

void under(GFX::Pass &pass) {
  if (::made.sheet != nullptr)
    VALUES::lay(pass, OPTIONS::NAME, *::made.sheet, ::standing);
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = OPTIONS::NAME,
      .stage = TURN,
      .rank = ::ASKED,
      .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = OPTIONS::NAME,
      .layout = OPTIONS::NAME,
      .rank = FACE::OPTIONS,
      .place = OPTIONS::placed,
      .under = ::under,
      .panel = OPTIONS::GROUND});

}  // namespace

auto PHOTO::VIEWS::OPTIONS::GET::barred() -> Flag { return ::made.barred; }
